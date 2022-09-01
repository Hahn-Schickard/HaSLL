#ifndef __HASSL_LOGGER_GLOBAL_PATTERN_EXAMPLE_HPP
#define __HASSL_LOGGER_GLOBAL_PATTERN_EXAMPLE_HPP

#include "ExampleInterface.hpp"
#include "LoggerManager.hpp"

#include <chrono>
#include <memory>
#include <thread>

namespace HaSLL {
struct GlobalPattern_Example : ExampleInterface {
  GlobalPattern_Example(LoggerPtr some_external_logger)
      : logger(LoggerManager::registerTypedLogger(this)),
        external_logger(some_external_logger) {}

  ~GlobalPattern_Example() { logger->deregister(); }

  void run() {
    logger->log(SeverityLevel::INFO,
        "We can even change global logging pattern at runtime!");

    external_logger->log(
        SeverityLevel::INFO, "Some logging before pattern change!");

    logger->log(SeverityLevel::INFO, "Changing the pattern now!");
#ifdef ASYNC_LOGGING
    // Sleep for some time to give enought time for other examples and flushing
    // to do their stuff.
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
#endif
    LoggerManager::configurePattern(
        ">>>>>>>>> %H:%M:%S %z %n %^ %v %$ <<<<<<<<<");
    logger->log(SeverityLevel::INFO, "This is how the new pattern looks like!");
    external_logger->log(
        SeverityLevel::INFO, "It affects external things too!");
  }

private:
  LoggerPtr logger;
  LoggerPtr external_logger;
};
} // namespace HaSLL

#endif //__HASSL_LOGGER_GLOBAL_PATTERN_EXAMPLE_HPP