/**
 * @file SPD_SinkInterface.hpp
 * @author Dovydas Girdvainis (dovydas.girdvainis@hahn-schickard.de)
 * @version 0.1
 * @date 2022-09-01
 *
 * @copyright Copyright (c) 2022
 *
 */

#ifndef __HASLL_SINK_INTERFACE_HPP
#define __HASLL_SINK_INTERFACE_HPP

#include "SPD_SeverityLevel.hpp"
#include "spdlog/sinks/base_sink.h"

#include <functional>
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
class SPD_SinkInterface : public spdlog::sinks::base_sink<Mutex> {
public:
  /**
   * @brief Constructs a new Sink Interface
   *
   * @param formatting_pattern - default formatting pattern for the sink.
   * Provide an empty string if no custom formatting is required. (Global
   * pattern will be used). This pattern is overriden by setting a new global
   * pattern.
   * @param output_callback - function pointer to message printing function (for
   * example std::cout << msg;)
   * @param flush_callback - function pointer to stream flushing function (for
   * example std::cout << std::flush();)
   */
  SPD_SinkInterface(const std::string& formatting_pattern,
      std::function<void(SeverityLevel, std::string)> output_callback,
      std::function<void()> flush_callback)
      : sink_it_CB(output_callback), flush_CB(flush_callback) {
    this->set_pattern(formatting_pattern);
  }

protected:
  void sink_it_(const spdlog::details::log_msg& msg) override {
    spdlog::memory_buf_t formatted;
    this->formatter_->format(msg, formatted);
    sink_it_CB(getSeverityLevel(msg.level), fmt::to_string(formatted));
  }

  void flush_() override { flush_CB(); }

private:
  std::function<void(SeverityLevel, std::string)> sink_it_CB;
  std::function<void()> flush_CB;
};

#include "spdlog/details/null_mutex.h"
#include <mutex>
using SPD_SinkInterface_mt = SPD_SinkInterface<std::mutex>;
using SPD_SinkInterface_st = SPD_SinkInterface<spdlog::details::null_mutex>;
} // namespace HaSLL
#endif //__HASLL_SINK_INTERFACE_HPP