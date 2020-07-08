#ifndef __HASSL_LOGGER_RAII_EXAMPLE_HPP
#define __HASSL_LOGGER_RAII_EXAMPLE_HPP

#include "ExampleInterface.hpp"
#include "LoggerRepository.hpp"

#include <memory>

namespace HaSLL {
class TestRAIIClass {
public:
  TestRAIIClass(int variable)
      : logger_(LoggerRepository::getInstance().registerTypedLoger(this)),
        variable_(variable) {
    logger_->log(SeverityLevel::INFO, "You can also use templated "
                                      "LoggerRepository::getInstance()."
                                      "registerTypedLoger(this) call to get "
                                      "the "
                                      "name!");
  }

  ~TestRAIIClass() {
    logger_->log(SeverityLevel::TRACE,
                 "You can also expliciltly clean up your logger!");
    LoggerRepository::getInstance().deregisterLoger(logger_->getName());
    logger_->flushMessages();
  }

  TestRAIIClass(const TestRAIIClass &) = delete;
  TestRAIIClass &operator=(TestRAIIClass &) = delete;

  void doStuff() {
    logger_->log(SeverityLevel::INFO, "Some stuff was done {} times!",
                 variable_);
  }

private:
  std::shared_ptr<Logger> logger_;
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