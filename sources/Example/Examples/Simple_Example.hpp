#ifndef __HASSL_LOGGER_SIMPLE_EXAMPLE_HPP
#define __HASSL_LOGGER_SIMPLE_EXAMPLE_HPP

#include "ExampleInterface.hpp"
#include "LoggerManager.hpp"

#include <memory>

namespace HaSLL {

struct Simple_Example : ExampleInterface {
  Simple_Example() : logger(LoggerManager::registerLogger("Simple_Example")) {}

  ~Simple_Example() {
    // You can explicitly deregister a logger, however, it is not necessary if
    // you solely own the logger ptr
    logger->deregister();
  }

  void run() {
    logger->log(SeverityLevel::DEBUG,
        "Take note! Severity level defaults to DEBUG level, thus lower "
        "levels will not be logged!");
    logger->log(SeverityLevel::TRACE, "This message will not be logged!");
    logger->configure(SeverityLevel::TRACE);

    logger->log(SeverityLevel::TRACE,
        "However, you can change logging level at runtime!");

    logger->log(SeverityLevel::ERROR, "Some error message with arg: {}", 1);
    logger->log(
        SeverityLevel::WARNING, "Easy padding in numbers like {:08d}", 12);
    logger->log(SeverityLevel::CRITICAL,
        "Support for int: {0:d};  hex: {0:x};  oct: {0:o}; bin: {0:b}",
        42);
    logger->log(SeverityLevel::INFO, "Support for floats {:03.2f}", 1.23456);
    logger->log(SeverityLevel::INFO,
        "Positional args are {1} {0}...",
        "too",
        "supported");
    logger->log(
        SeverityLevel::DEBUG, "things can be {:>30}", "right aligned as well!");
  }

private:
  LoggerPtr logger;
};
} // namespace HaSLL
#endif //__HASSL_LOGGER_SIMPLE_EXAMPLE_HPP