#ifndef __HASSL_LOGGER_LOGED_IN_CLASS_EXAMPLE_HPP
#define __HASSL_LOGGER_LOGED_IN_CLASS_EXAMPLE_HPP

#include "ExampleInterface.hpp"
#include "LoggerManager.hpp"

#include <memory>
#include <typeinfo>

namespace HaSLL {
class ExampleLogableClass {
public:
  ExampleLogableClass()
      : logger_(LoggerManager::registerLogger("ExampleLogbableClass")) {
    logger_->log(SeverityLevel::DEBUG,
        "You can use typeid(), to get the class name: {} as the name "
        "of the logger",
        typeid(this).name());
    logger_->log(SeverityLevel::WARNING,
        "Be careful though! typeid() does not have a standard output! It "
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
    logger_->log(SeverityLevel::INFO,
        "It will be automatically destroyed once "
        "it runs out of the Dtor scope!");
    logger_->log(SeverityLevel::INFO,
        "If you are using Logger as a class field, you will have to call the "
        "Logger::deregister() method to cleanup logger resources!");
    logger_->deregister();
  }

private:
  LoggerPtr logger_;
};

struct LoggedInClass_Example : ExampleInterface {

  LoggedInClass_Example() : logger(LoggerManager::registerTypedLogger(this)) {}

  ~LoggedInClass_Example() {
    logger->log(SeverityLevel::INFO, "You can log during destruction as well!");
    logger->deregister();
  }

  void run() {
    auto example = ExampleLogableClass();
    example.doSomeStuff();
  }

private:
  LoggerPtr logger;
};
} // namespace HaSLL

#endif //__HASSL_LOGGER_LOGED_IN_CLASS_EXAMPLE_HPP