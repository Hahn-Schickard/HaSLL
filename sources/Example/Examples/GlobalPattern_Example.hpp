#ifndef __HASLL_LOGGER_GLOBAL_PATTERN_EXAMPLE_HPP
#define __HASLL_LOGGER_GLOBAL_PATTERN_EXAMPLE_HPP

#include "ExampleInterface.hpp"
#include "LoggerManager.hpp"

#include <chrono>
#include <memory>
#include <thread>

namespace HaSLL {
struct GlobalPattern_Example : ExampleInterface {
  explicit GlobalPattern_Example(const LoggerPtr& some_external_logger)
      : logger(LoggerManager::registerTypedLogger(this)),
        external_logger(some_external_logger) {}

  ~GlobalPattern_Example() final { logger->deregister(); }

  void run() final {
    logger->log(SeverityLevel::Info,
        "We can even change global logging pattern at runtime!");

    external_logger->log(
        SeverityLevel::Info, "Some logging before pattern change!");

    logger->log(SeverityLevel::Info, "Changing the pattern now!");
#ifdef ASYNC_LOGGING
    // Sleep for some time to give enought time for other examples and flushing
    // to do their stuff.
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
#endif
    LoggerManager::configure(">>>>>>>>> %H:%M:%S %z %n %^ %v %$ <<<<<<<<<");
    logger->log(SeverityLevel::Info, "This is how the new pattern looks like!");
    external_logger->log(
        SeverityLevel::Info, "It affects external things too!");
  }

private:
  LoggerPtr logger;
  LoggerPtr external_logger;
};
} // namespace HaSLL

#endif //__HASLL_LOGGER_GLOBAL_PATTERN_EXAMPLE_HPP