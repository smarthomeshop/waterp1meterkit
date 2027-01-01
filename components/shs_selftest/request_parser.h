#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace esphome::shs_selftest {
// Never interpret text inside an Improv frame (including a Wi-Fi credential)
// as a test request. No allocation, no echo of host data or stored credentials.
class RequestParser {
 public:
  template<class Start, class Forward>
  void feed(uint8_t b, uint32_t now, Start start, Forward forward) {
    if (mode_ != IDLE && !(mode_ == FRAME && used_ >= 6) && uint32_t(now - last_ms_) > 1000) reset_();
    last_ms_ = now;
    if (mode_ == IDLE) {
      if (b == 'I') mode_ = FRAME;
      else if (b == 'S') mode_ = LINE;
      else return;
    }
    if (mode_ == DROP) {
      if (b == '\n') reset_();
      return;
    }
    if (mode_ == FRAME) {
      frame_[used_++] = b;
      if (used_ <= 6 && b != "IMPROV"[used_-1]) {
        reset_();
      } else if (used_ >= 10 && used_ == 10U + frame_[8]) {
        forward(frame_, used_);
        reset_();
      }
      return;
    }
    constexpr char prefix[] = "SHS_TEST/1 start ";
    constexpr size_t offset = sizeof(prefix)-1;
    if (b != '\n') {
      if (used_ >= offset+33) { mode_ = DROP; return; }
      frame_[used_++] = b;
      return;
    }
    size_t n = used_;
    reset_();
    if (n && frame_[n-1]=='\r') --n;
    if (n != offset + NONCE_SIZE || std::memcmp(frame_, prefix, offset)) return;
    for (size_t i = offset; i < n; ++i) {
      const auto c = frame_[i];
      if (!(('a' <= c && c <= 'f') || ('0' <= c && c <= '9'))) return;
    }
    const auto *nonce = frame_ + offset;
    for (const auto &seen : recent_)
      if (std::memcmp(seen, nonce, NONCE_SIZE) == 0) return;
    std::memcpy(recent_[next_], nonce, NONCE_SIZE);
    next_ = (next_ + 1) % RECENT_COUNT;
    start();
  }
 private:
  enum Mode : uint8_t { IDLE, LINE, FRAME, DROP } mode_{IDLE};
  static constexpr size_t NONCE_SIZE = 32;
  static constexpr size_t RECENT_COUNT = 8;
  uint8_t recent_[RECENT_COUNT][NONCE_SIZE]{};
  size_t next_{0};
  uint32_t last_ms_{0};
  uint8_t frame_[265]{};
  size_t used_{0};
  void reset_() { used_=0; mode_=IDLE; }
};
}  // namespace esphome::shs_selftest
