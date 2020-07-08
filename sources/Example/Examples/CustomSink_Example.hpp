#ifndef __HASSL_LOGGER_CUSTOM_SINK_EXAMPLE_HPP
#define __HASSL_LOGGER_CUSTOM_SINK_EXAMPLE_HPP

#include "ExampleInterface.hpp"
#include "SinkInterface.hpp"

#include <functional>
#include <iostream>

namespace HaSLL {

void sinkOutput(std::string msg) { std::cout << msg; }

void flushStream() { std::cout << std::flush; }

struct CustomSink_Example : ExampleInterface {
  CustomSink_Example(std::string formatting_pattern) {
#ifdef ASYNC_LOGGING
    custom_sink = std::make_shared<SinkInterface_mt>(
        formatting_pattern, std::bind(&sinkOutput, std::placeholders::_1),
        std::bind(&flushStream));
#else
    custom_sink = std::make_shared<SinkInterface_st>(
        formatting_pattern, std::bind(&sinkOutput, std::placeholders::_1),
        std::bind(&flushStream));
#endif
  }

  void run() { LoggerRepository::registerSink(custom_sink); }

private:
  std::shared_ptr<spdlog::sinks::sink> custom_sink;
};
} // namespace HaSLL

#endif //__HASSL_LOGGER_CUSTOM_SINK_EXAMPLE_HPP