/**
 * @file Logger.hpp
 * @author Dovydas Girdvainis (dovydas.girdvainis@hahn-schickard.de)
 * @version 0.1
 * @date 2020-03-04
 *
 * @copyright Copyright (c) 2020
 *
 */
#ifndef __HASLL_SINK_INTERFACE_HPP
#define __HASLL_SINK_INTERFACE_HPP

#include "spdlog/sinks/base_sink.h"

#include <functional>
#include <string>

namespace HaSLL {

template <typename Mutex>

class SinkInterface : public spdlog::sinks::base_sink<Mutex> {
public:
  SinkInterface(const std::string &formatting_pattern,
                std::function<void(std::string)> output_callback,
                std::function<void()> flush_callback)
      : sink_it_CB(output_callback), flush_CB(flush_callback) {
    this->set_pattern(formatting_pattern);
  }

protected:
  void sink_it_(const spdlog::details::log_msg &msg) {
    spdlog::memory_buf_t formatted;
    this->formatter_->format(msg, formatted);
    sink_it_CB(fmt::to_string(formatted));
  }
  void flush_() { flush_CB(); }

private:
  std::function<void(std::string)> sink_it_CB;
  std::function<void()> flush_CB;
};

#include "spdlog/details/null_mutex.h"
#include <mutex>
using SinkInterface_mt = SinkInterface<std::mutex>;
using SinkInterface_st = SinkInterface<spdlog::details::null_mutex>;
} // namespace HaSLL
#endif //__HASLL_SINK_INTERFACE_HPP