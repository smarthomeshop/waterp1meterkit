#include "../components/shs_selftest/request_parser.h"
#include <cassert>
#include <string>
#include <string_view>

int main() {
  esphome::shs_selftest::RequestParser parser;
  constexpr char first[] = "SHS_TEST/1 start 0123456789abcdef0123456789abcdef\n";
  constexpr char second[] = "SHS_TEST/1 start fedcba9876543210fedcba9876543210\n";
  int requests = 0, frames = 0;
  auto send = [&](std::string_view input, uint32_t now = 0) {
    for (auto byte : input)
      parser.feed(byte, now, [&] { ++requests; }, [&](auto, auto) { ++frames; });
  };
  send("SHS_TEST/1 start waterp1meterkit-v4-wifi\n");
  send("SHS_TEST/1 start 0123456789ABCDEF0123456789abcdef\n");
  send("SHS_TEST/1 start 0123456789abcdef0123456789abcde\n");
  std::string header{"IMPROV\x01\x03\x33", 9};
  send(header);
  assert(std::string_view(first).size() == 0x33 - 1);
  send(std::string(first) + "x" + "z", 2000);
  assert(requests == 0 && frames == 1);
  send(first, 2001);
  send(first, 2002);
  assert(requests == 1);
  send(second, 2003);
  send(first, 2004);
  assert(requests == 2);
}
