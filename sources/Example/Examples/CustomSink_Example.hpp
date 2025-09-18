#ifndef __HASLL_LOGGER_CUSTOM_SINK_EXAMPLE_HPP
#define __HASLL_LOGGER_CUSTOM_SINK_EXAMPLE_HPP

#include "ExampleInterface.hpp"
#include "LoggerManager.hpp"
#include "SinkInterface.hpp"

#include <functional>
#include <iostream>

namespace HaSLL {

struct CustomSink : public SinkInterface {
  explicit CustomSink(const std::string& pattern) : pattern_(pattern) {}

  void sink_it(const std::string& msg, SeverityLevel level) final {
    if (level == SeverityLevel::Error || level == SeverityLevel::Critical) {
      // @attention It is not a good idea to use a cout/cerr stream in Custom
      // sink implementations, since these streams are used when Log to Standard
      // Output is activated, but for simplicities sake, we use it here as an
      // example. Take note, it is even worse idea when using Async logging,
      // since a data race could cause a seg fault
      std::cerr << "Error Sink: " << msg;
    }
  }

  void flush_it() final { std::cerr << std::flush; }

  std::string pattern() const final { return pattern_; }

private:
  std::string pattern_;
};

struct CustomSink_Example : ExampleInterface {
  explicit CustomSink_Example(const std::string& pattern) : pattern_(pattern) {}

  ~CustomSink_Example() override = default;

  void run() final {
    LoggerManager::addSink(std::make_shared<CustomSink>(pattern_));
    auto logger = LoggerManager::registerLogger("CustomSink_Example");
    logger->error("Log something on error level");
    logger->flush();
  }

private:
  std::string pattern_;
};
} // namespace HaSLL

#endif //__HASLL_LOGGER_CUSTOM_SINK_EXAMPLE_HPP