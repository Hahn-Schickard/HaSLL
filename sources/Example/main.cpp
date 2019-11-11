#include "LoggerRepository.hpp"

#include <typeinfo>

using namespace std;
using namespace HaSLL;

class Example {
public:
  Example()
      : logger_(LoggerRepository::getInstance().registerLoger("Example")) {
    logger_->log(SeverityLevel::DEBUG, "The name of this class: {}",
                 typeid(this).name());
    logger_->log(SeverityLevel::TRACE, "Ctor called!");
  }

  ~Example() { logger_->log(SeverityLevel::TRACE, "Dtor called!"); }

private:
  shared_ptr<Logger> logger_;
};

int main() {

  auto logger = LoggerRepository::getInstance().registerLoger("Main");

  logger->log(SeverityLevel::WARNNING, "Welcome to a frontend for spdlog!");
  logger->log(SeverityLevel::TRACE, "This message will not be logged!");

  logger->log(SeverityLevel::DEBUG,
              "Take note! Severity level defaults to DEBUG level!");
  LoggerRepository::getInstance().configure(SeverityLevel::TRACE);

  logger->log(SeverityLevel::TRACE,
              "However, you can change logging level at runtime!");

  logger->log(SeverityLevel::ERROR, "Some error message with arg: {}", 1);
  logger->log(SeverityLevel::WARNNING, "Easy padding in numbers like {:08d}",
              12);
  logger->log(SeverityLevel::CRITICAL,
              "Support for int: {0:d};  hex: {0:x};  oct: {0:o}; bin: {0:b}",
              42);
  logger->log(SeverityLevel::INFO, "Support for floats {:03.2f}", 1.23456);
  logger->log(SeverityLevel::INFO, "Positional args are {1} {0}..", "too",
              "supported");
  logger->log(SeverityLevel::DEBUG, "{:<30}", "left aligned");

  logger->log(SeverityLevel::INFO, "Logging inside classes: ");
  Example *example = new Example();
  delete example;

  logger->log(SeverityLevel::INFO, "Logging outside classes again...");

  LoggerRepository::getInstance().configure_pattern(
      ">>>>>>>>> %H:%M:%S %z %^ %v %$ <<<<<<<<<");
  logger->log(SeverityLevel::INFO,
              "We can even change global logging pattern at runtime!");

  exit(0);
}