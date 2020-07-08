#ifndef __HASSL_LOGGER_LOGED_IN_CLASS_EXAMPLE_HPP
#define __HASSL_LOGGER_LOGED_IN_CLASS_EXAMPLE_HPP

#include "ExampleInterface.hpp"
#include "LoggerRepository.hpp"

#include <memory>
#include <typeinfo>

namespace HaSLL {
class ExampleLogableClass {
public:
  ExampleLogableClass()
      : logger_(LoggerRepository::getInstance().registerLoger(
            "ExampleLogbableClass")) {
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
                 std::string(__func__));
  }

  void doSomeStuff() {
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
  std::shared_ptr<Logger> logger_;
};

struct LogedInClass_Example : ExampleInterface {

  LogedInClass_Example()
      : logger(LoggerRepository::getInstance().registerLoger(
            LoggerRepository::getInstance().getTypeName(this))) {}

  ~LogedInClass_Example() {
    logger->log(SeverityLevel::INFO,
                "Logging after the logable object cleanup.");
    logger->flushMessages();
  }

  void run() {
    logger->log(SeverityLevel::INFO, "Logging inside classes: ");

    ExampleLogableClass example = ExampleLogableClass();
    example.doSomeStuff();
  }

  std::shared_ptr<Logger> logger;
};
} // namespace HaSLL

#endif //__HASSL_LOGGER_LOGED_IN_CLASS_EXAMPLE_HPP