#pragma once
#include <ArduinoJson.h>
#include <dsmr_parser/util.h>
#include "esphome/components/socket/socket.h"
#include <algorithm>
#include <array>
#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <memory>
#include <string>
#include <string_view>

// Invoked only by the optional SmartEVSE package. No reads from cached entities,
// no changes to the meter's request line and no write access to charger settings.
namespace shs_evse {
using View = std::string_view;
using Values = std::array<int, 3>;
inline int digits(View v) {
  if (v.empty() || v.size() > 7) return -1;
  int r = 0;
  for (char c : v) {
    if (c < '0' || c > '9') return -1;
    r = r * 10 + c - '0';
  }
  return r;
}
inline bool local_ip(View ip) {
  if (ip.size() > 15) return false;
  int oct[4];
  for (int i = 0; i < 4; i++) {
    size_t pos = ip.find('.');
    if ((pos == View::npos) != (i == 3)) return false;
    auto s = ip.substr(0, pos);
    if (s.empty() || s.size() > 3 || (s.size() > 1 && s[0] == '0')) return false;
    oct[i] = digits(s);
    if (oct[i] < 0 || oct[i] > 255) return false;
    if (i < 3) ip.remove_prefix(pos + 1);
  }
  return oct[3] > 0 && oct[3] < 255 &&
         (oct[0] == 10 || (oct[0] == 172 && oct[1] >= 16 && oct[1] <= 31) ||
          (oct[0] == 192 && oct[1] == 168));
}
// Dutch and Belgian DSMR timestamps are local CET (W) or CEST (S).
inline int64_t epoch(View t) {
  if (t.size() != 13 || (t.back() != 'W' && t.back() != 'S')) return -1;
  int y = digits(t.substr(0, 2)), m = digits(t.substr(2, 2)), d = digits(t.substr(4, 2));
  int h = digits(t.substr(6, 2)), mi = digits(t.substr(8, 2)), s = digits(t.substr(10, 2));
  if (y < 20 || m < 1 || m > 12 || d < 1 || h < 0 || h > 23 || mi < 0 || mi > 59 || s < 0 || s > 59)
    return -1;
  constexpr int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  int past = 0;
  for (int i = 1; i <= m; i++) {
    int len = days[i - 1] + (i == 2 && y % 4 == 0);
    if (i == m) {
      if (d > len) return -1;
    } else
      past += len;
  }
  return 946684800LL + 86400LL * (y * 365 + (y + 3) / 4 + past + d - 1) +
         3600 * (h - (t.back() == 'S' ? 2 : 1)) + mi * 60 + s;
}
// Strict integer parsing, no locale, signs, exponential or floating-point special values.
inline int number(View raw, View unit, unsigned decimals) {
  if (raw.size() <= unit.size() || !raw.ends_with(unit)) return -1;
  raw.remove_suffix(unit.size());
  if (!decimals) return digits(raw);
  if (raw.size() <= decimals + 1 || raw[raw.size() - 1 - decimals] != '.') return -1;
  int a = digits(raw.substr(0, raw.size() - 1 - decimals)), b = digits(raw.substr(raw.size() - decimals));
  if (a < 0 || a > 999 || b < 0) return -1;
  return a * (decimals == 1 ? 10 : 1000) + b;
}
inline int current_ma(View data) {
  if (!data.ends_with("*A")) return -1;
  data.remove_suffix(2);
  auto pos = data.find('.');
  int units = digits(data.substr(0, pos));
  if (units < 0 || units > 100) return -1;
  if (pos == View::npos) return units * 1000;
  auto part = data.substr(pos + 1);
  int fraction = digits(part);
  if (fraction < 0 || part.size() > 3) return -1;
  return units * 1000 + fraction * (part.size() == 1 ? 100 : part.size() == 2 ? 10 : 1);
}
struct Reading {
  int64_t stamp = 0;
  Values da{};
  bool parse(View bytes, int phases) {
    // Even on legacy profiles with crc_check disabled, validate *this* frame.
    if ((phases != 1 && phases != 3) || bytes.size() > 4096 || bytes.find('\0') != View::npos ||
        !dsmr_parser::DsmrUnencryptedTelegram::from_bytes(bytes, true))
      return false;
    int seen[3] = {};
    int totals[2] = {-1, -1};
    int value[3][4] = {};
    bool time_seen = false;
    while (!bytes.empty()) {
      size_t e = bytes.find("\r\n");
      if (e == View::npos) return false;
      auto line = bytes.substr(0, e);
      bytes.remove_prefix(e + 2);
      if (line.starts_with("0-0:1.0.0(")) {
        if (time_seen || !line.ends_with(")")) return false;
        time_seen = true;
        stamp = epoch(line.substr(10, line.size() - 11));
        if (stamp < 0) return false;
      }
      if (!line.starts_with("1-0:")) continue;
      if (phases == 1 && (line.starts_with("1-0:1.7.0(") || line.starts_with("1-0:2.7.0("))) {
        int &total = totals[line[4] - '1'];
        if (total >= 0 || !line.ends_with(")")) return false;
        total = number(line.substr(10, line.size() - 11), "*kW", 3);
        if (total < 0) return false;
        continue;
      }
      if (line.size() < 11 || !line.substr(6).starts_with(".7.0(")) continue;
      // OBIS columns: voltage, RMS current, active import, active export.
      constexpr int codes[3][4] = {{32, 31, 21, 22}, {52, 51, 41, 42}, {72, 71, 61, 62}};
      int key = digits(line.substr(4, 2)), p = -1, f = -1;
      for (int phase = 0; phase < 3; phase++)
        for (int field = 0; field < 4; field++)
          if (key == codes[phase][field]) {
            p = phase;
            f = field;
          }
      if (p < 0) continue;
      if (p >= phases || seen[p] & (1 << f) || !line.ends_with(")")) return false;
      auto data = line.substr(11, line.size() - 12);
      int v = f == 0 ? number(data, "*V", 1) : f == 1 ? current_ma(data) : number(data, "*kW", 3);
      if (v < 0) return false;
      seen[p] |= 1 << f;
      value[p][f] = v;
    }
    if (!time_seen) return false;
    // Only on a confirmed single-phase service can totals substitute for
    // both L1 powers. Never mix sources, split totals or infer a missing phase.
    if (phases == 1 && seen[0] == 3 && totals[0] >= 0 && totals[1] >= 0) {
      value[0][2] = totals[0];
      value[0][3] = totals[1];
      seen[0] = 15;
    }
    da.fill(0);
    for (int p = 0; p < phases; p++) {
      int v = value[p][0], rms = value[p][1], in = value[p][2], out = value[p][3];
      if (seen[p] != 15 || v < 2000 || v > 2550 || rms > 100000 || (in && out)) return false;
      // Do not infer the effective current from active power alone. Reject large
      // discrepancies, round imports upward, never round exports away from zero.
      int watts = in + out;
      if (watts > 25500 || std::abs(watts * 10000 - rms * v) > 1000 * v) return false;
      int active = watts * 100 / v;
      da[p] = out ? -std::min(active, rms / 100) : std::max((rms + 99) / 100, (watts * 100 + v - 1) / v);
    }
    return true;
  }
};

// Parse the two framing formats supported by the local endpoint. Never accept a
// partial response, a redirect or an HTTP success code without the JSON echo.
enum class Result { pending, failed, rejected, accepted };
inline Result check_json(View body, bool settings, const Values &sent) {
  JsonDocument filter, doc;
  if (settings) {
    filter["settings"]["mains_meter"] = true;
    filter["evse"]["loadbl"] = true;
    filter["mode"] = true;
  } else
    filter["original"] = true;
  if (filter.overflowed() || body.empty() || body.front() != '{' || body.back() != '}' ||
      body.find('\0') != View::npos ||
      deserializeJson(doc, body.data(), body.size(), DeserializationOption::Filter(filter),
                      DeserializationOption::NestingLimit(8)) ||
      doc.overflowed())
    return Result::rejected;
  if (settings) {
    JsonVariantConst mode = doc["mode"];
    JsonVariantConst role = doc["evse"]["loadbl"];
    if (doc["settings"]["mains_meter"] != "API" || !role.is<int>() || (role != 0 && role != 1) ||
        (mode != "SMART" && mode != "SOLAR"))
      return Result::rejected;
  } else {
    for (int i = 0; i < 3; i++) {
      char key[] = {'L', char('1' + i), 0};
      JsonVariantConst v = doc["original"][key];
      if (!v.is<int>() || v.as<int>() != sent[i]) return Result::rejected;
    }
  }
  return Result::accepted;
}
inline Result response(char *buf, size_t count, bool settings, const Values &sent) {
  View wire(buf, count);
  size_t end = wire.find("\r\n\r\n");
  if (end == View::npos) return count > 768 ? Result::failed : Result::pending;
  auto h = wire.substr(0, end + 2);
  if (!h.starts_with("HTTP/1.1 200 ") && !h.starts_with("HTTP/1.0 200 ")) return Result::failed;
  size_t body_at = end + 4;
  wire.remove_prefix(body_at);
  size_t cl = h.find("\r\nContent-Length: ");
  if (h.find("\r\nTransfer-Encoding: chunked\r\n") != View::npos) {
    if (cl != View::npos) return Result::failed;
    // First pass must not move any bytes until the last chunk arrives.
    size_t dst = 0;
    for (int pass = 0; pass < 2; pass++) {
      View in = wire;
      for (;;) {
        size_t e = in.find("\r\n");
        if (e == View::npos) return Result::pending;
        if (!e || e > 6) return Result::failed;
        size_t n = 0;
        for (char c : in.substr(0, e)) {
          if (c >= '0' && c <= '9')
            n = n * 16 + c - '0';
          else if (c >= 'A' && c <= 'F')
            n = n * 16 + c - 'A' + 10;
          else if (c >= 'a' && c <= 'f')
            n = n * 16 + c - 'a' + 10;
          else
            return Result::failed;
        }
        in.remove_prefix(e + 2);
        if (n > 4096) return Result::failed;
        if (in.size() < n + 2) return Result::pending;
        if (in.substr(n, 2) != "\r\n") return Result::failed;
        if (!n) {
          if (in.size() != 2) return Result::failed;
          break;
        }
        if (pass) {
          std::memmove(buf + dst, in.data(), n);
          dst += n;
        }
        in.remove_prefix(n + 2);
      }
    }
    return check_json(View(buf, dst), settings, sent);
  }
  if (cl == View::npos) return Result::failed;
  auto len = h.substr(cl + 18);
  int n = digits(len.substr(0, len.find("\r\n")));
  if (n <= 0 || n > 4096 || wire.size() > size_t(n)) return Result::failed;
  return wire.size() == size_t(n) ? check_json(wire, settings, sent) : Result::pending;
}

// One non-blocking request at a time. No DNS, redirects, persistent queue or retry
// of old readings. The buffer only exists while a request is in flight.
struct Client {
  std::unique_ptr<esphome::socket::Socket> sock;
  std::unique_ptr<char[]> data;
  char tx[176]{};
  size_t used = 0, pos = 0, len = 0, cap = 0;
  bool connecting = false, settings = false;
  Values sent{};
  uint32_t start = 0;
  void cancel() {
    sock.reset();
    data.reset();
  }
  bool open(const char *ip, bool check, const Values &a, uint32_t now) {
    using namespace esphome::socket;
    cancel();
    start = now;
    sent = a;
    settings = check;
    used = pos = 0;
    cap = check ? 4608 : 768;
    data.reset(new (std::nothrow) char[cap]);
    if (!data) return false;
    int n = check ? std::snprintf(tx, sizeof(tx),
                                  "GET /settings HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", ip)
                  : std::snprintf(tx, sizeof(tx),
                                  "POST /currents?L1=%d&L2=%d&L3=%d HTTP/1.1\r\nHost: %s\r\nContent-Length: "
                                  "0\r\nConnection: close\r\n\r\n",
                                  a[0], a[1], a[2], ip);
    if (n <= 0 || size_t(n) >= sizeof(tx)) return false;
    len = n;
    sockaddr_in dest{};
    auto *addr = reinterpret_cast<sockaddr *>(&dest);
    auto sz = set_sockaddr(addr, sizeof(dest), ip, 80);
    if (!sz) return false;
    sock = esphome::socket::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (!sock || sock->setblocking(false) != 0) return false;
    connecting = sock->connect(addr, sz) != 0;
    return !connecting || errno == EINPROGRESS;
  }
  Result poll(uint32_t now) {
    using namespace esphome::socket;
    if (!sock || now - start >= 950) return Result::failed;
    if (connecting) {
      int err = 0;
      auto r = poll_connect(*sock, err);
      if (r == ConnectPollResult::CONNECT_POLL_RESULT_PENDING) return Result::pending;
      if (r == ConnectPollResult::CONNECT_POLL_RESULT_ERROR) return Result::failed;
      connecting = false;
    }
    if (pos < len) {
      auto n = sock->write(tx + pos, len - pos);
      if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) return Result::pending;
      if (n <= 0) return Result::failed;
      pos += n;
      return Result::pending;
    }
    auto n = sock->read(data.get() + used, cap - used);
    if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) return Result::pending;
    if (n <= 0) return Result::failed;
    used += n;
    auto r = response(data.get(), used, settings, sent);
    return used == cap && r == Result::pending ? Result::failed : r;
  }
};

struct Bridge {
  Client client;
  std::string host;
  Reading next;
  uint32_t last_rx = 0, last_post = 0, checked_at = 0, accepted_at = 0, last_report = 0, cooldown = 0,
           failed_at = 0;
  uint32_t count = 0, reported_count = 0;
  int64_t newest = 0;
  int phases = 0;
  bool enabled = false, reset_required = false, queued = false, checked = false, confirmed = false;
  bool posted = false, known = false, healthy = false;
  unsigned failures = 0;
  const char *state = "Off", *reported = nullptr;
  const char *status() const { return state; }
  bool valid(uint32_t now) const {
    return enabled && healthy && now - last_rx <= 2500 && now - accepted_at <= 2500;
  }
  float age(uint32_t now) const { return confirmed ? float((now - accepted_at) / 1000) : NAN; }
  uint32_t errors() const { return count; }
  bool changed(uint32_t now) {
    if (reported == state &&
        (!enabled || now - last_report < 1000 || (!confirmed && count == reported_count)))
      return false;
    reported_count = count;
    reported = state;
    last_report = now;
    return true;
  }
  void stop(const char *msg) {
    client.cancel();
    healthy = queued = checked = false;
    state = msg;
  }
  void fail(uint32_t now, const char *msg) {
    stop(msg);
    count++;
    failed_at = now;
    if (failures < 3) failures++;
    cooldown = failures >= 3 ? 30000 : 3000;
  }
  static bool fresh(int64_t stamp, int64_t utc) {
    return utc >= 1577836800 && stamp >= utc - 3 && stamp <= utc + 1;
  }
  void sample(View text, uint32_t now, int64_t utc) {
    if (!enabled) return;
    Reading frame;
    if (!frame.parse(text, phases)) {
      known = false;
      count++;
      stop("Invalid P1 / phase / CRC");
      return;
    }
    if (!fresh(frame.stamp, utc)) {
      known = false;
      stop(utc < 1577836800 ? "Waiting for clock" : "P1 time mismatch");
      return;
    }
    if (frame.stamp == newest) return;  // A duplicate must never refresh the timeout.
    if (frame.stamp < newest) {
      known = false;
      count++;
      stop("Out-of-order P1");
      return;
    }
    bool continuous = known && now - last_rx <= 2500 && frame.stamp - newest <= 2;
    newest = frame.stamp;
    last_rx = now;
    known = true;
    if (!continuous) {
      stop("Waiting for next P1");
      return;
    }
    if (cooldown && now - failed_at < cooldown) return;
    next = frame;
    queued = true;
  }
  void tick(uint32_t now, bool on, View ip, int n, int64_t utc = std::time(nullptr)) {
    if (!on) reset_required = false;
    if (!on || ip != host || phases != n) {
      if (on && enabled) reset_required = true;
      enabled = false;
      known = confirmed = posted = false;
      newest = 0;
      failures = cooldown = 0;
      if (host != ip) host.assign(ip.data(), ip.size());
      phases = n;
      if (!on) {
        stop("Off");
        return;
      }
    }
    if (reset_required) {
      stop("Switch off and on");
      return;
    }
    if (!local_ip(ip)) {
      stop("Check local IP");
      return;
    }
    if (n != 1 && n != 3) {
      stop("Select phases");
      return;
    }
    if (!enabled) {
      enabled = true;
      state = "Waiting for P1";
    }
    // A second integration can stall the event loop even while each meter frame
    // remains fresh. Fresh input is not proof of delivery.
    if (healthy && now - accepted_at > 2500) {
      healthy = false;
      state = "No recent confirmation";
      ++count;
    }
    if (confirmed && now - accepted_at > 86400000UL) confirmed = false;
    if (posted && now - last_post >= 1000) posted = false;
    if (known && now - last_rx > 2500) {
      known = false;
      count++;
      stop("No fresh P1");
      return;
    }
    if (cooldown) {
      if (now - failed_at < cooldown) return;
      cooldown = 0;
    }
    if ((client.sock || queued) &&
        (!fresh(newest, utc) || now - last_rx > 1500 ||
         (client.sock && !client.settings && client.pos < client.len && now - last_rx > 700))) {
      stop("Stale P1");
      return;
    }
    if (client.sock) {
      auto r = client.poll(now);
      if (r == Result::pending) return;
      bool settings = client.settings;
      client.cancel();
      if (r != Result::accepted) {
        fail(now, r == Result::rejected ? (settings ? "Check API / role / mode" : "Reading rejected")
                                        : "Connection failed");
        return;
      }
      if (settings) {
        checked = true;
        checked_at = client.start;
      } else {
        healthy = confirmed = true;
        failures = 0;
        accepted_at = now;
        state = "Accepted";
      }
    }
    if (!queued) return;
    if (!checked || now - checked_at >= 10000) {
      if (!client.open(host.c_str(), true, next.da, now)) fail(now, "Connection failed");
      return;
    }
    if (posted) return;
    queued = false;
    if (now - last_rx > 500) return;  // Never send a frame delayed behind other integrations.
    if (!client.open(host.c_str(), false, next.da, now)) {
      fail(now, "Connection failed");
      return;
    }
    posted = true;
    last_post = now;
  }
};
static Bridge bridge;
inline void receive(const char *p, size_t n, uint32_t now) {
  if (bridge.enabled) bridge.sample(View(p, n), now, std::time(nullptr));
}
}  // namespace shs_evse
