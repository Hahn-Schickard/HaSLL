#ifndef __HASSL_LOGGER_CUSTOM_SINK_EXAMPLE_HPP
#define __HASSL_LOGGER_CUSTOM_SINK_EXAMPLE_HPP

#include "ExampleInterface.hpp"
#include "LoggerManager.hpp"
#include "SPD_Sink.hpp"

#include <functional>
#include <iostream>

namespace HaSLL {

void sinkIt(SeverityLevel level, std::string msg) {
  if (level == SeverityLevel::Error || level == SeverityLevel::Critical) {
    // @attention It is not a good idea to use a cout/cerr stream in Custom sink
    // implementations, since these streams are used when Log to Standard Output
    // is activated, but for simplicities sake, we use it here as an example.
    // Take note, it is even worse idea when using Async logging, since a data
    // race could cause a seg fault
    std::cerr << "Error Sink: " << msg;
  }
}

void flushIt() { std::cerr << std::flush; }

SinkInterfacePtr makeSink(const std::string& pattern) {
#ifdef ASYNC_LOGGING
  return std::make_unique<SPD_Sink_mt>(pattern,
      std::bind(&sinkIt, std::placeholders::_1, std::placeholders::_2),
      std::bind(&flushIt));
#else
  return std::make_unique<SPD_Sink_st>(pattern,
      std::bind(&sinkIt, std::placeholders::_1, std::placeholders::_2),
      std::bind(&flushIt));
#endif
}

struct CustomSink_Example : ExampleInterface {
  CustomSink_Example(const std::string& pattern) : pattern_(pattern) {}

  void run() { LoggerManager::addSink(makeSink(pattern_)); }

private:
  std::string pattern_;
};
} // namespace HaSLL

#endif //__HASSL_LOGGER_CUSTOM_SINK_EXAMPLE_HPP