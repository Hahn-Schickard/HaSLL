#include "LoggerRepository.hpp"

#include <typeinfo>

using namespace std;
using namespace HaSLL;

class ExampleLogableClass {
public:
  ExampleLogableClass()
      : logger_(LoggerRepository::getInstance().registerLoger(
            "ExampleLogableClass")) {
    logger_->log(SeverityLevel::DEBUG,
                 "You can use typeid(), to get the class name: {} as the name "
                 "of the logger",
                 typeid(this).name());
    logger_->log(
        SeverityLevel::WARNNING,
        "Be careful though! typeid() dos not have a standard output! It "
        "might give you a mangled result or even an empty string!");
    logger_->log(SeverityLevel::INFO,
                 "You could use __func__ macro to get the name: {} instead. "
                 "However, not all compilers support this...",
                 string(__func__));
    logger_->log(SeverityLevel::DEBUG,
                 "Dont forget to save the logger as a shared_ptr<>! Doing so "
                 "will save the you the hassle of getting it from the logger "
                 "repository in the long run!");
  }

  ~ExampleLogableClass() {
    logger_->log(SeverityLevel::TRACE,
                 "You dont need to clean up the logger pointer in Dtor, since "
                 "it is a smart pointer!");
    logger_->log(SeverityLevel::INFO, "It will be automatically destroyed once "
                                      "it runs out of the Dtor scope!");
  }

private:
  shared_ptr<Logger> logger_;
};

int main() {

  auto logger = LoggerRepository::getInstance().registerLoger("Main");

  logger->log(SeverityLevel::WARNNING,
              "Welcome to a frontend library for the spdlog! Logging library "
              "for most of your needs (^-°)");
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
  ExampleLogableClass *example = new ExampleLogableClass();

  logger->log(SeverityLevel::WARNNING,
              "Logging something outside of the object...");

  auto object_logger =
      LoggerRepository::getInstance().getLogger("ExampleLogableClass");

  object_logger->log(
      SeverityLevel::DEBUG,
      "We can log the object logs outside of the object as well!");

  delete example;

  logger->log(SeverityLevel::INFO, "Logging after the logable object cleanup.");

  object_logger->log(
      SeverityLevel::CRITICAL,
      "BE CARFEUL THOUGH! If you get a shared_ptr from an object and it is "
      "destroyed, you will still be able to log messages to it untill you "
      "released it! This is due to the nature of shared_ptr itself, which "
      "states that no single instance of shared_ptr should destroy the target "
      "object (*_*)");

  LoggerRepository::getInstance().configure_pattern(
      ">>>>>>>>> %H:%M:%S %z %^ %v %$ <<<<<<<<<");
  logger->log(SeverityLevel::INFO,
              "We can even change global logging pattern at runtime!");

  exit(0);
}