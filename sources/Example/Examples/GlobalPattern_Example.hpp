#ifndef __HASSL_LOGGER_GLOBAL_PATTERN_EXAMPLE_HPP
#define __HASSL_LOGGER_GLOBAL_PATTERN_EXAMPLE_HPP

#include "ExampleInterface.hpp"
#include "LoggerRepository.hpp"

#include <chrono>
#include <memory>
#include <thread>

namespace HaSLL {
struct GlobalPattern_Example : ExampleInterface {
  GlobalPattern_Example(std::shared_ptr<Logger> some_external_logger)
      : logger(LoggerRepository::getInstance().registerLoger(
            LoggerRepository::getInstance().getTypeName(this))),
        external_logger(some_external_logger) {}

  void run() {
    logger->log(SeverityLevel::INFO,
                "We can even change global logging pattern at runtime!");

    external_logger->log(SeverityLevel::INFO,
                         "Some logging before pattern change!");

    logger->log(SeverityLevel::INFO, "Changing the pattern now!");
    logger->flushMessages();
#ifdef ASYNC_LOGGING
    // Sleep for some time to give enought time for other examples and flushing
    // to do their stuff.
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
#endif
    LoggerRepository::getInstance().configurePattern(
        ">>>>>>>>> %H:%M:%S %z %n %^ %v %$ <<<<<<<<<");
    logger->log(SeverityLevel::INFO, "This is how the new pattern looks like!");
    external_logger->log(SeverityLevel::INFO,
                         "It affects external things too!");
    logger->flushMessages();
  }

private:
  std::shared_ptr<Logger> logger;
  std::shared_ptr<Logger> external_logger;
};
} // namespace HaSLL

#endif //__HASSL_LOGGER_GLOBAL_PATTERN_EXAMPLE_HPP