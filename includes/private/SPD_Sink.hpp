/**
 * @file SPD_SinkInterface.hpp
 * @author Dovydas Girdvainis (dovydas.girdvainis@hahn-schickard.de)
 * @version 0.1
 * @date 2022-09-01
 *
 * @copyright Copyright (c) 2022
 *
 */

#ifndef __HASLL_SPD_SINK_HPP
#define __HASLL_SPD_SINK_HPP

#include "SPD_SeverityLevel.hpp"
#include "spdlog/details/null_mutex.h"
#include "spdlog/sinks/base_sink.h"

#include <functional>
#include <mutex>
#include <string>

namespace HaSLL {

/**
 * @brief A custom sink interface for spdlog messages
 *
 * Allows adding new type of message sinks to all ot the loggers within the
 * registry
 *
 * @tparam Mutex
 */
template <typename Mutex>
struct SPD_Sink : public spdlog::sinks::base_sink<Mutex> {
  using Sinker = std::function<void(const std::string&, SeverityLevel)>;
  using Flusher = std::function<void()>;

  /**
   * @brief Constructs a new Sink Interface
   *
   * @param formatting_pattern - default formatting pattern for the sink.
   * Provide an empty string if no custom formatting is required. (Global
   * pattern will be used). This pattern is overriden by setting a new global
   * pattern.
   * @param sinker - function pointer to message printing function (for
   * example std::cout << msg;)
   * @param flusher - function pointer to stream flushing function (for
   * example std::cout << std::flush();)
   */
  SPD_Sink(const std::string& formatting_pattern,
      const Sinker& sinker,
      const Flusher& flusher)
      : sinker_(sinker), flusher_(flusher) {
    this->set_pattern(formatting_pattern);
  }

  ~SPD_Sink() override = default;

protected:
  void sink_it_(const spdlog::details::log_msg& msg) override {
    spdlog::memory_buf_t formatted;
    spdlog::sinks::base_sink<Mutex>::formatter_->format(msg, formatted);
    sinker_(fmt::to_string(formatted), getSeverityLevel(msg.level));
  }

  void flush_() override { flusher_(); }

private:
  Sinker sinker_;
  Flusher flusher_;
};

using SPD_Sink_mt = SPD_Sink<std::mutex>;
using SPD_Sink_st = SPD_Sink<spdlog::details::null_mutex>;
} // namespace HaSLL
#endif //__HASLL_SPD_SINK_HPP