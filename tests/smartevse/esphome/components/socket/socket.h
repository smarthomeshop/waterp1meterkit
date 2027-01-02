#pragma once
#include <sys/socket.h>
#include <netinet/in.h>
#include <string>
#include <memory>
#include <cstddef>
#include <cassert>
#include <cerrno>
#include <cstring>
#include <algorithm>
namespace esphome::socket {
enum class ConnectPollResult { CONNECT_POLL_RESULT_PENDING, CONNECT_POLL_RESULT_ERROR, OK };
static std::string wire, reply;
static int opened = 0;
static bool refused = false, hang = false;
struct Socket {
  int setblocking(bool b) {
    assert(!b);
    return 0;
  }
  int connect(sockaddr *, socklen_t) {
    errno = EINPROGRESS;
    return -1;
  }
  ssize_t write(const void *buf, size_t sz) {
    sz = std::min(sz, size_t(61));
    wire.append((const char *)buf, sz);
    return sz;
  }
  ssize_t read(void *buf, size_t sz) {
    if (reply.empty()) {
      errno = EWOULDBLOCK;
      return -1;
    }
    sz = std::min({sz, reply.size(), size_t(37)});
    std::memcpy(buf, reply.data(), sz);
    reply.erase(0, sz);
    return sz;
  }
};
inline socklen_t set_sockaddr(sockaddr *, socklen_t n, const char *, uint16_t port) {
  assert(port == 80);
  return n;
}
inline std::unique_ptr<Socket> socket(int, int, int) {
  opened++;
  wire.clear();
  reply.clear();
  return std::make_unique<Socket>();
}
inline ConnectPollResult poll_connect(Socket &, int &) {
  return refused ? ConnectPollResult::CONNECT_POLL_RESULT_ERROR
         : hang  ? ConnectPollResult::CONNECT_POLL_RESULT_PENDING
                 : ConnectPollResult::OK;
}
}  // namespace esphome::socket
