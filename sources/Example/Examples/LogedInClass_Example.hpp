#ifndef __HASLL_LOGGER_LOGED_IN_CLASS_EXAMPLE_HPP
#define __HASLL_LOGGER_LOGED_IN_CLASS_EXAMPLE_HPP

#include "ExampleInterface.hpp"
#include "LoggerManager.hpp"

#include <memory>
#include <typeinfo>

namespace HaSLL {
class ExampleLoggableClass {
public:
  ExampleLoggableClass()
      : logger_(LoggerManager::registerLogger("ExampleLoggbableClass")) {
    logger_->log(SeverityLevel::Debug,
        "You can use typeid(), to get the class name: {} as the name "
        "of the logger",
        typeid(this).name());
    logger_->log(SeverityLevel::Warning,
        "Be careful though! typeid() does not have a standard output! It "
        "might give you a mangled result or even an empty string!");
    logger_->log(SeverityLevel::Info,
        "You could use __func__ macro to get the name: {} instead. "
        "However, not all compilers support this...",
        std::string(__func__));
  }

  void doSomeStuff() const {
    logger_->log(SeverityLevel::Debug,
        "Dont forget to save the logger as a shared_ptr<>! Doing so "
        "will save the you the hassle of getting it from the logger "
        "repository in the long run!");
  }

  ~ExampleLoggableClass() {
    logger_->log(SeverityLevel::Trace,
        "You dont need to clean up the logger pointer in Dtor, since "
        "it is a smart pointer!");
    logger_->log(SeverityLevel::Info,
        "It will be automatically destroyed once "
        "it runs out of the Dtor scope, if this class is the sole owner of the "
        "logger ptr!");
  }

private:
  LoggerPtr logger_;
};

struct LoggedInClass_Example : ExampleInterface {

  LoggedInClass_Example() : logger(LoggerManager::registerTypedLogger(this)) {}

  ~LoggedInClass_Example() override = default;

  void run() final {
    {
      auto* example = new ExampleLoggableClass();
      example->doSomeStuff();
      delete example;
    }
    try {
      LoggerManager::getLogger("ExampleLoggbableClass");
      logger->critical("This should never be logged!");
    } catch (const std::out_of_range&) {
      logger->info("ExampleLoggableClass was automatically cleaned-up!");
    } catch (const std::exception&) {
      logger->critical("Oh no, something bad has happened!");
    }
  }

private:
  LoggerPtr logger;
};
} // namespace HaSLL

#endif //__HASLL_LOGGER_LOGED_IN_CLASS_EXAMPLE_HPP