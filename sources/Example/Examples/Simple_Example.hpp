#ifndef __HASLL_LOGGER_SIMPLE_EXAMPLE_HPP
#define __HASLL_LOGGER_SIMPLE_EXAMPLE_HPP

#include "ExampleInterface.hpp"
#include "LoggerManager.hpp"

#include <memory>

namespace HaSLL {

struct Simple_Example : ExampleInterface {
  Simple_Example() : logger(LoggerManager::registerLogger("Simple_Example")) {}

  ~Simple_Example() final {
    // You can explicitly deregister a logger, however, it is not necessary if
    // you solely own the logger ptr
    logger->deregister();
  }

  void run() final {
    logger->log(SeverityLevel::Debug,
        "Take note! Severity level defaults to Debug level, thus lower "
        "levels will not be logged!");
    logger->log(SeverityLevel::Trace, "This message will not be logged!");
    logger->setLevel(SeverityLevel::Trace);

    logger->log(SeverityLevel::Trace,
        "However, you can change logging level at runtime!");

    logger->log(SeverityLevel::Error, "Some error message with arg: {}", 1);
    logger->log(
        SeverityLevel::Warning, "Easy padding in numbers like {:08d}", 12);
    logger->log(SeverityLevel::Critical,
        "Support for int: {0:d};  hex: {0:x};  oct: {0:o}; bin: {0:b}",
        42);
    logger->log(SeverityLevel::Info, "Support for floats {:03.2f}", 1.23456);
    logger->log(SeverityLevel::Info,
        "Positional args are {1} {0}...",
        "too",
        "supported");
    logger->log(
        SeverityLevel::Debug, "things can be {:>30}", "right aligned as well!");
  }

private:
  LoggerPtr logger;
};
} // namespace HaSLL
#endif //__HASLL_LOGGER_SIMPLE_EXAMPLE_HPP