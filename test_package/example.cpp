#include "HaSLL/LoggerManager.hpp"
#include "HaSLL/SPD_LoggerRepository.hpp"

#include <exception>
#include <iostream>

using namespace std;
using namespace HaSLL;

void printException(const exception& e, int level = 0) {
  cerr << string(level, ' ') << "Exception: " << e.what() << endl;
  try {
    rethrow_if_nested(e);
  } catch (const exception& nested_exception) {
    printException(nested_exception, level + 1);
  } catch (...) {
  }
}

class TestRAIIClass {
public:
  TestRAIIClass(int variable)
      : logger_(LoggerManager::registerTypedLogger(this)), variable_(variable) {
    logger_->log(SeverityLevel::INFO, "Test automatic logger name deduction");
  }

  TestRAIIClass(const TestRAIIClass&) = delete;
  TestRAIIClass& operator=(TestRAIIClass&) = delete;

  void doStuff() {
    logger_->log(SeverityLevel::INFO,
        "Test member field logging. variable_ is {}",
        variable_);
  }

private:
  LoggerPtr logger_;
  int variable_;
};

class ExampleLogableClass {
public:
  ExampleLogableClass()
      : logger_(LoggerManager::registerLogger("ExampleLogbableClass")) {
    logger_->log(SeverityLevel::INFO,
        "Test simple logger field instantiation at {}",
        std::string(__func__));
  }

  void doSomeStuff() {
    logger_->log(SeverityLevel::DEBUG, "Test logging in a method call");
  }

  ~ExampleLogableClass() {
    logger_->log(SeverityLevel::TRACE, "Test explicit deregistration");
    logger_->deregister();
  }

private:
  LoggerPtr logger_;
};

int main() {
  try {
    LoggerManager::initialise(make_shared<SPD_LoggerRepository>());
    auto logger = LoggerManager::registerLogger("Main");

    logger->log(SeverityLevel::INFO, "Test simple logger");
    { auto example = make_unique<ExampleLogableClass>(); }

    logger->log(SeverityLevel::INFO, "Test post loggable cleanup");

    TestRAIIClass test(10);
    LoggerManager::configure(">>>>>>>>> %H:%M:%S %z %n %^ %v %$ <<<<<<<<<");
    logger->log(SeverityLevel::INFO, "Test configuration change");
    test.doStuff();

    logger.reset();
    LoggerManager::terminate();

    cout << "Integration test successful." << endl;
    exit(EXIT_SUCCESS);
  } catch (const exception& ex) {
    cerr << "Integration test failed." << endl;
    printException(ex);
  }
}
