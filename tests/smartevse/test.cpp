#include "shs_evse.h"
#include <dsmr_parser/fields.h>
#include <dsmr_parser/parser.h>
#include <cassert>
#include <iostream>
using namespace shs_evse;
namespace net = esphome::socket;
static std::string stamp = "270102120000W";
static std::string seal(std::string s) {
  s += "!";
  unsigned crc = 0;
  for (unsigned char c : s) {
    crc ^= c;
    for (int j = 0; j < 8; j++) crc = (crc >> 1) ^ ((crc & 1) ? 0xa001 : 0);
  }
  char t[12];
  snprintf(t, sizeof(t), "%04X\r\n", crc);
  return s + t;
}
static std::string raw(std::string t, int p = 3, bool be = false) {
  std::string msg =
      be ? "/FLU5\\1234567890\r\n\r\n0-0:96.1.4(50217)\r\n" : "/ISK5\\1234567890\r\n\r\n1-3:0.2.8(50)\r\n";
  msg += "0-0:1.0.0(" + t + ")\r\n";
  for (int i = 0; i < p; i++) {
    auto pre = "1-0:" + std::to_string(3 + 2 * i);
    msg += pre + "2.7.0(230.0*V)\r\n";
    msg += pre + "1.7.0(" + std::string(i == 0 ? "010" : i == 1 ? "005" : "000") + "*A)\r\n";
    auto power = "1-0:" + std::to_string(2 + 2 * i);
    msg += power + "1.7.0(" + std::string(i == 0 ? "02.300" : "00.000") + "*kW)\r\n";
    msg += power + "2.7.0(" + std::string(i == 1 ? "01.150" : "00.000") + "*kW)\r\n";
  }
  return msg;
}
static std::string frame(int second, int phases = 3) {
  auto t = stamp;
  t[10] = '0' + second / 10;
  t[11] = '0' + second % 10;
  return seal(raw(t, phases));
}
static std::string replace1(std::string x, std::string a, std::string b) {
  size_t i = x.find(a);
  assert(i != std::string::npos);
  x.replace(i, a.size(), b);
  return x;
}
static std::string chunk(std::string s) {
  char h[20];
  snprintf(h, sizeof(h), "%zx\r\n", s.size());
  return std::string(h) + s + "\r\n";
}
static std::string http(const std::string &body, bool chunks = true) {
  std::string h = "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\n";
  return chunks ? h + "Transfer-Encoding: chunked\r\n\r\n" + chunk(body.substr(0, 1)) +
                      chunk(body.substr(1)) + "0\r\n\r\n"
                : h + "Content-Length: " + std::to_string(body.size()) + "\r\n\r\n" + body;
}
static std::string settings = R"({"mode":"SMART","evse":{"loadbl":0},"settings":{"mains_meter":"API"}})";
static std::string echo = R"({"original":{"L1":100,"L2":-50,"L3":0},"TOTAL":50})";
static const Values expected{100, -50, 0};
static void test_data() {
  {
    using namespace dsmr_parser;
    using namespace dsmr_parser::fields;
    using Real =
        ParsedData<timestamp, voltage_l1, current_l1, power_delivered_l1, power_returned_l1, voltage_l2,
                   current_l2, power_delivered_l2, power_returned_l2, voltage_l3, current_l3,
                   power_delivered_l3, power_returned_l3, power_delivered, power_returned>;
    Real d;
    auto example = seal(replace1(replace1(raw(stamp), "000*A", "003*A"), "61.7.0(00.000", "61.7.0(00.690"));
    auto tg = DsmrUnencryptedTelegram::from_bytes(example, true);
    assert(tg && DsmrParser::parse(d, *tg));
    assert(d.timestamp_present && d.timestamp == stamp && d.voltage_l1_present && d.voltage_l2_present &&
           d.voltage_l3_present);
    assert(d.current_l1_present && d.current_l2_present && d.current_l3_present);
    assert(d.current_l1.int_val() == 10000 && d.current_l2.int_val() == 5000 &&
           d.current_l3.int_val() == 3000);
    assert(d.power_delivered_l1_present && d.power_delivered_l2_present && d.power_delivered_l3_present);
    assert(d.power_returned_l1_present && d.power_returned_l2_present && d.power_returned_l3_present);
    assert(d.power_delivered_l1.int_val() == 2300 && d.power_returned_l2.int_val() == 1150 &&
           d.power_delivered_l3.int_val() == 690);
    Reading m;
    assert(m.parse(example, 3) && m.da == Values({100, -50, 30}));
    auto one = replace1(replace1(replace1(raw(stamp, 1, true), "010*A", "010.02*A"), "21.7.0(", "1.7.0("),
                        "22.7.0(", "2.7.0(");
    auto single = seal(one);
    Real b;
    auto be = DsmrUnencryptedTelegram::from_bytes(single, true);
    assert(be && DsmrParser::parse(b, *be) && b.current_l1.int_val() == 10020 &&
           b.power_delivered.int_val() == 2300 && b.power_returned_present && !b.power_delivered_l1_present);
    assert(m.parse(single, 1) && m.da == Values({101, 0, 0}));
    assert(!m.parse(single, 3));
    assert(!m.parse(seal(one + "1-0:52.7.0(230.0*V)\r\n"), 1));
    assert(!m.parse(seal(one + "1-0:21.7.0(02.300*kW)\r\n"), 1));
    assert(!m.parse(seal(one + "1-0:1.7.0(02.300*kW)\r\n"), 1));
    assert(!m.parse(seal(replace1(one, "2.7.0(00.000", "x.7.0(00.000")), 1));
    assert(!m.parse(seal(replace1(replace1(raw(stamp), "21.7.0(", "1.7.0("), "22.7.0(", "2.7.0(")), 3));
    assert(!m.parse(seal(replace1(replace1(raw(stamp), "21.7.0(", "36.7.0("), "22.7.0(", "37.7.0(")), 3));
    assert(m.parse(seal(replace1(raw(stamp), "005*A", "004.951*A")), 3) && m.da[1] == -49);
    for (auto invalid : {"100.001*A", "010.2222*A", ".5*A", "010.*A", "-10*A", "010*mA", "1e1*A"})
      assert(!m.parse(seal(replace1(one, "010.02*A", invalid)), 1));
    std::cout
        << "Reference DSMR parser verified signed phases and single-phase totals with fractional currents\n";
  }
  assert(epoch(stamp) == 1798887600LL);
  assert(epoch("270102130000S") == epoch(stamp));
  assert(epoch("270229120000W") == -1 && epoch("280229120000W") > 0);
  assert(epoch("270102240000W") == -1 && epoch("270102120000X") == -1);
  assert(local_ip("10.2.3.4") && local_ip("172.31.0.1") && local_ip("192.168.1.20"));
  for (auto bad : {"", "host", "http://10.2.3.4", "10.2.3.4/", "1.1.1.1", "127.0.0.1", "172.32.0.1",
                   "192.168.1.255", "10.010.0.1", "10.0.0.0", "10.0.1.256", "10.0.1.2\nX"})
    assert(!local_ip(bad));
  for (bool be : {false, true})
    for (int p : {1, 3}) {
      auto s = raw(stamp, p, be);
      auto good = seal(s);
      Reading m;
      assert(m.parse(good, p) && m.da[0] == 100 && m.da[1] == (p == 3 ? -50 : 0) && m.da[2] == 0);
      assert(!m.parse(good, 4 - p));
      for (size_t i = 0; i < good.size(); i++) {
        auto bad = good;
        bad[i] ^= 1;
        assert(!m.parse(bad, p));
      }
      assert(!m.parse(s + "!\r\n", p));
      assert(!m.parse(s + "!zzzz\r\n", p));
      for (auto q : {"1.0.0(", "32.7.0(", "31.7.0(", "21.7.0(", "22.7.0("})
        assert(!m.parse(seal(replace1(s, q, "x")), p));
      for (auto q : {"52.7.0(", "51.7.0(", "41.7.0(", "42.7.0(", "72.7.0(", "71.7.0(", "61.7.0(", "62.7.0("})
        if (p == 3) assert(!m.parse(seal(replace1(s, q, "x")), p));
      for (auto v : {"nan", "0.0", "999.0", "23.0", "-23.0", "230v0"})
        assert(!m.parse(seal(replace1(s, "230.0", v)), p));
      assert(!m.parse(seal(replace1(s, "010*A", "012*A")), p));
      assert(!m.parse(seal(replace1(s, "00.000*kW", "01.000*kW")), p));
      assert(!m.parse(seal(s + "1-0:32.7.0(230.0*V)\r\n"), p));
      assert(!m.parse(seal(s + "0-0:1.0.0(" + stamp + ")\r\n"), p));
    }
  Reading m;
  assert(m.parse(seal(replace1(raw(stamp), "02.300", "02.301")), 3) && m.da[0] == 101);
  assert(m.parse(seal(replace1(raw(stamp), "01.150", "01.149")), 3) && m.da[1] == -49);
}
static void test_http() {
  for (bool check : {false, true})
    for (bool chunked : {false, true}) {
      auto s = http(check ? settings : echo, chunked);
      for (size_t i = 0; i < s.size(); i++) assert(response(s.data(), i, check, expected) == Result::pending);
      assert(response(s.data(), s.size(), check, expected) == Result::accepted);
    }
  for (auto bad :
       {std::string("{}"), std::string(R"({"TOTAL":"not allowed on slave"})"), replace1(echo, "-50", "50"),
        replace1(echo, "L2", "L4"), replace1(echo, "100", "100.5"), replace1(echo, "100", "\"100\"")})
    assert(check_json(bad, false, expected) == Result::rejected);
  for (auto bad : {replace1(settings, "SMART", "NORMAL"), replace1(settings, "API", "Sensorbox"),
                   replace1(settings, ":0", ":2")})
    assert(check_json(bad, true, expected) == Result::rejected);
  assert(check_json(replace1(settings, "SMART", "SOLAR"), true, expected) == Result::accepted);
  auto wrong = replace1(http(echo), "200", "302");
  assert(response(wrong.data(), wrong.size(), false, expected) == Result::failed);
}
static void test_lifecycle(uint32_t zero) {
  Bridge b;
  const auto utc = epoch(stamp);
  const std::string host = "192.168.1.20";
  auto tick = [&](unsigned ms, bool on = true) { b.tick(zero + ms, on, host, 3, utc + ms / 1000); };
  auto feed = [&](unsigned sec) { b.sample(frame(sec), zero + sec * 1000, utc + sec); };
  auto respond = [&](unsigned t, std::string body) {
    int active = net::opened;
    net::reply = http(body);
    for (unsigned i = 25; i <= 450 && net::opened == active && b.client.sock; i += 25) tick(t + i);
  };
  int start = net::opened;
  tick(0, false);
  feed(0);
  tick(100, false);
  assert(net::opened == start);
  tick(200);
  b.sample(frame(0), zero + 200, 0);
  assert(View(b.status()) == "Waiting for clock");
  feed(1);
  tick(1000);
  assert(net::opened == start);
  feed(2);
  tick(2000);
  assert(b.client.settings);
  respond(2000, settings);
  assert(net::wire.empty() && !b.client.settings && b.client.sock);
  respond(2400, echo);
  assert(net::wire.starts_with("POST /currents?L1=100&L2=-50&L3=0 HTTP/1.1"));
  assert(b.valid(zero + 2900) && b.age(zero + 2900) == 0);
  b.sample(frame(2), zero + 2950, utc + 2);
  tick(3000);
  assert(net::opened == start + 2);
  feed(3);
  tick(3300);
  respond(3300, echo);
  assert(b.valid(zero + 3700));
  for (unsigned t = 4000; t <= 6000; t += 1000) {
    b.sample(frame(3), zero + t, utc + t / 1000);
    tick(t);
  }
  assert(net::opened == start + 3 && !b.valid(zero + 6000));
  feed(7);
  tick(7000);
  assert(!b.client.sock);
  feed(8);
  tick(8000);
  respond(8000, replace1(settings, "SMART", "NORMAL"));
  assert(!b.valid(zero + 8500) && !b.client.sock && net::wire.starts_with("GET /settings"));
  int prev = net::opened;
  feed(9);
  tick(9000);
  feed(10);
  tick(10000);
  assert(net::opened == prev);
  feed(11);
  tick(11000);
  feed(12);
  tick(12000);
  respond(12000, settings);
  respond(12400, "{}");
  assert(View(b.status()) == "Reading rejected");
  feed(13);
  tick(13000);
  feed(14);
  tick(14000);
  feed(15);
  tick(15000);
  feed(16);
  tick(16000);
  net::hang = true;
  tick(16400);
  tick(16975);
  net::hang = false;
  assert(b.cooldown == 30000 && !b.valid(zero + 16975));
  prev = net::opened;
  for (unsigned sec = 17; sec < 47; sec++) {
    feed(sec);
    tick(sec * 1000);
  }
  assert(net::opened == prev);
  feed(47);
  tick(47000);
  respond(47000, settings);
  respond(47400, echo);
  assert(b.valid(zero + 47900));
  feed(48);
  tick(48000);
  tick(48025, false);
  assert(!b.client.sock && !b.enabled);
  tick(49000);
  feed(49);
  feed(50);
  tick(50800);
  respond(50800, settings);
  assert(!b.client.sock && net::wire.starts_with("GET /settings"));
  b.tick(zero + 51500, true, "192.168.1.21", 3, utc + 51);
  assert(!b.enabled && b.reset_required);
  tick(52000, false);
  tick(52025);
  assert(b.enabled);
  feed(53);
  feed(54);
  tick(54000);
  assert(b.client.sock);
  b.sample(frame(54, 1), zero + 54050, utc + 54);
  assert(!b.client.sock && !b.valid(zero + 54100));
  b.sample(frame(53), zero + 54100, utc + 54);
  assert(View(b.status()) == "Out-of-order P1");
  tick(58000);
  b.sample(frame(30), zero + 58000, utc + 58);
  tick(58025);
  assert(!b.client.sock && !b.valid(zero + 58025));
}

static void stalled_reader() {
  Bridge b;
  auto utc = epoch(stamp);
  auto tick = [&](uint32_t t) { b.tick(t, true, "10.0.0.25", 3, utc + t / 1000); };
  tick(0);
  for (unsigned second = 1; second <= 6; second++) {
    uint32_t t = second * 1000;
    b.sample(frame(second), t, utc + second);
    if (second > 2) {
      tick(t + 850);
      continue;
    }
    for (unsigned j = 0; j < 800; j += 25) {
      tick(t + j);
      if (b.client.sock && !net::wire.empty() && net::reply.empty() && b.client.used == 0)
        net::reply = http(b.client.settings ? settings : echo);
    }
  }
  assert(!b.valid(6850));
  assert(View(b.status()) != "Accepted");
}

static void long_run(int phases) {
  Bridge b;
  int64_t utc = epoch(stamp);
  unsigned posts = 0, acks = 0;
  auto zero = UINT32_MAX - 40000U;
  for (unsigned ms = 0; ms < 3600000; ms += 25) {
    if (ms % 1000 == 0) {
      time_t meter = utc + ms / 1000 + 3600;
      char t[20];
      std::strftime(t, sizeof(t), "%y%m%d%H%M%SW", std::gmtime(&meter));
      auto msg = seal(raw(t, phases));
      b.sample(msg, zero + ms, utc + ms / 1000);
      b.sample(msg, zero + ms, utc + ms / 1000);
    }
    b.tick(zero + ms, true, "10.0.0.20", phases, utc + ms / 1000);
    if (b.client.sock && b.client.pos == b.client.len && net::reply.empty() && b.client.used == 0) {
      if (!b.client.settings) {
        posts++;
        assert(net::wire.find(phases == 1 ? "L1=100&L2=0&L3=0" : "L1=100&L2=-50&L3=0") != std::string::npos);
      }
      net::reply = http(b.client.settings ? settings : phases == 1 ? replace1(echo, "-50", "0") : echo);
    }
    if (b.confirmed && b.accepted_at == zero + ms) acks++;
    if (ms >= 3000 && !b.valid(zero + ms)) {
      fprintf(stderr, "failed at %u phase %d: %s age %.0f posts %u acks %u last_rx %u last_post %u\n", ms,
              phases, b.status(), b.age(zero + ms), posts, acks, b.last_rx - zero, b.last_post - zero);
      assert(false);
    }
  }
  printf("1h simulation %d phase(s): %u posts, %u acknowledgements, %u errors\n", phases, posts, acks,
         b.errors());
  assert(acks == posts && posts <= 3599 && posts >= 3500 && !b.errors());
}
int main() {
  long_run(1);
  long_run(3);
  stalled_reader();
  test_data();
  test_http();
  test_lifecycle(0);
  test_lifecycle(UINT32_MAX - 2500);
  puts(
      "PASS DSMR NL/BE, CRC, phase consistency, time, direction, HTTP acknowledgement, timeout, restart, "
      "cooldown, rollover");
}
