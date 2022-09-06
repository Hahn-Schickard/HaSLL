#ifndef __HASSL_LOGGER_CUSTOM_SINK_EXAMPLE_HPP
#define __HASSL_LOGGER_CUSTOM_SINK_EXAMPLE_HPP

#include "ExampleInterface.hpp"
#include "SPD_SinkInterface.hpp"

#include <functional>
#include <iostream>

namespace HaSLL {

void sinkIt(SeverityLevel level, std::string msg) {
  if (level == SeverityLevel::ERROR || level == SeverityLevel::CRITICAL) {
    // @attention It is not a good idea to use a cout/cerr stream in Custom sink
    // implementations, since these streams are used when Log to Standard Output
    // is activated, but for simplicities sake, we use it here as an example.
    // Take note, it is even worse idea when using Async logging, since a data
    // race could cause a seg fault
    std::cerr << "Error Sink: " << msg;
  }
}

void flushIt() { std::cerr << std::flush; }

struct CustomSink_Example : ExampleInterface {
  CustomSink_Example(
      SPD_LoggerRepositoryPtr registry, std::string formatting_pattern)
      : logger_registry_(registry) {
#ifdef ASYNC_LOGGING
    custom_sink = std::make_shared<SPD_SinkInterface_mt>(formatting_pattern,
        std::bind(&sinkIt, std::placeholders::_1, std::placeholders::_2),
        std::bind(&flushIt));
#else
    custom_sink = std::make_shared<SPD_SinkInterface_st>(formatting_pattern,
        std::bind(&sinkOutput, std::placeholders::_1, std::placeholders::_2),
        std::bind(&flushStream));
#endif
  }

  void run() { logger_registry_->registerSink(custom_sink); }

private:
  SPD_LoggerRepositoryPtr logger_registry_;
  SPD_Logger::SinkPtr custom_sink;
};
} // namespace HaSLL

#endif //__HASSL_LOGGER_CUSTOM_SINK_EXAMPLE_HPP