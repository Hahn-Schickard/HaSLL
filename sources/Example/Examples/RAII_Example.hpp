#ifndef __HASSL_LOGGER_RAII_EXAMPLE_HPP
#define __HASSL_LOGGER_RAII_EXAMPLE_HPP

#include "ExampleInterface.hpp"
#include "LoggerManager.hpp"

#include <memory>

namespace HaSLL {
class TestRAIIClass {
public:
  TestRAIIClass(int variable)
      : logger_(LoggerManager::registerTypedLogger(this)), variable_(variable) {
    logger_->log(SeverityLevel::INFO,
        "You can also use templated "
        "LoggerManager::registerTypedLogger(this) "
        "method to get the name!");
  }

  ~TestRAIIClass() { logger_->deregister(); }

  TestRAIIClass(const TestRAIIClass&) = delete;
  TestRAIIClass& operator=(TestRAIIClass&) = delete;

  void doStuff() {
    logger_->log(
        SeverityLevel::INFO, "Some stuff was done {} times!", variable_);
  }

private:
  LoggerPtr logger_;
  int variable_;
};

struct RAII_Example : ExampleInterface {
  void run() {
    TestRAIIClass test(10);
    test.doStuff();
  }
};
} // namespace HaSLL

#endif //__HASSL_LOGGER_RAII_EXAMPLE_HPP