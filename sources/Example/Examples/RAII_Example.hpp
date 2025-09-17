#ifndef __HASLL_LOGGER_RAII_EXAMPLE_HPP
#define __HASLL_LOGGER_RAII_EXAMPLE_HPP

#include "ExampleInterface.hpp"
#include "LoggerManager.hpp"

#include <memory>

namespace HaSLL {
class TestRAIIClass {
public:
  explicit TestRAIIClass(int variable)
      : logger_(LoggerManager::registerTypedLogger(this)), variable_(variable) {
    logger_->log(SeverityLevel::Info,
        "You can also use templated "
        "LoggerManager::registerTypedLogger(this) "
        "method to get the name!");
  }

  TestRAIIClass(const TestRAIIClass&) = delete;
  TestRAIIClass& operator=(TestRAIIClass&) = delete;

  void doStuff() const {
    logger_->log(
        SeverityLevel::Info, "Some stuff was done {} times!", variable_);
  }

private:
  LoggerPtr logger_;
  int variable_;
};

struct RAII_Example : ExampleInterface {
  ~RAII_Example() override = default;

  void run() final {
    TestRAIIClass test(10);
    test.doStuff();
  }
};
} // namespace HaSLL

#endif //__HASLL_LOGGER_RAII_EXAMPLE_HPP