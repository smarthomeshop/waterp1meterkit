#pragma once
#include "esphome/core/automation.h"
#include "esphome/core/component.h"
#include "esphome/core/hal.h"
#include "esphome/components/logger/logger.h"
#include "esphome/components/uart/uart_component.h"
#include "request_parser.h"

// Custom logger settings can leave the console API out of the build.
#ifdef USE_LOGGER_CONSOLE
namespace esphome::shs_selftest {
class SelfTestConsole : public Component, public uart::UARTComponent {
 public:
  Trigger<> *get_request_trigger() { return &request_; }
  void set_forward_improv(bool on) { forward_ = on; }
  void loop() override {
    uint8_t b;
    const auto now = millis();
    for (size_t i=0; i<384 && logger::global_logger->console_read(b); ++i) {
      parser_.feed(b, now, [this]() { request_.trigger(); },
                   [this](const uint8_t *p, size_t n) {
        if (!forward_ || n > sizeof(rx_)-size_) return;
        for (size_t j=0; j<n; ++j) rx_[(head_+size_++) % sizeof(rx_)] = p[j];
      });
    }
  }
  size_t available() override { return size_; }
  bool peek_byte(uint8_t *data) override {
    if (!size_) return false;
    *data=rx_[head_];
    return true;
  }
  bool read_array(uint8_t *data,size_t len) override {
    if (len>size_) return false;
    for (size_t i=0; i<len; ++i) {
      data[i]=rx_[head_];
      head_=(head_+1) % sizeof(rx_);
    }
    size_-=len;
    return true;
  }
  void write_array(const uint8_t *data,size_t len) override {
    logger::global_logger->console_write(data,len);
  }
  uart::UARTFlushResult flush() override {
    return uart::UARTFlushResult::UART_FLUSH_RESULT_ASSUMED_SUCCESS;
  }
  void load_settings(bool) override {}
  void check_logger_conflict() override {}
 private:
  Trigger<> request_;
  RequestParser parser_;
  bool forward_{false};
  uint8_t rx_[512]{};
  size_t head_{0}, size_{0};
};
}  // namespace esphome::shs_selftest
#endif  // USE_LOGGER_CONSOLE
