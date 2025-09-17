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
  /**
   * @brief Constructs a new SPD Sink
   *
   */
  SPD_Sink(const SinkInterfacePtr& sink) : sink_(sink) {
    spdlog::sinks::base_sink<Mutex>::set_pattern(sink->pattern());
  }

  ~SPD_Sink() override = default;

protected:
  void sink_it_(const spdlog::details::log_msg& msg) override {
    spdlog::memory_buf_t formatted;
    spdlog::sinks::base_sink<Mutex>::formatter_->format(msg, formatted);
    sink_->sink_it(fmt::to_string(formatted), getSeverityLevel(msg.level));
  }

  void flush_() override { sink_->flush_it(); }

private:
  SinkInterfacePtr sink_;
};

using SPD_Sink_mt = SPD_Sink<std::mutex>;
using SPD_Sink_st = SPD_Sink<spdlog::details::null_mutex>;
} // namespace HaSLL
#endif //__HASLL_SPD_SINK_HPP