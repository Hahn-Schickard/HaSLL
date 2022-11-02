#include "HaSLL/LoggerManager.hpp"
#include "HaSLL/SPD_LoggerRepository.hpp"

using namespace std;
using namespace HaSLL;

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

int main() {
  auto logger_repo = make_shared<SPD_LoggerRepository>();
  LoggerManager::initialise(logger_repo);
  auto logger = LoggerManager::registerLogger("Main");

  logger->log(SeverityLevel::WARNING,
      "Welcome to a frontend library for the spdlog! Logging library "
      "for most of your needs (^-°)");
  logger->log(SeverityLevel::TRACE, "This message will not be logged!");

  logger->log(SeverityLevel::DEBUG,
      "Take note! Severity level defaults to DEBUG level!");
  LoggerManager::configure(SeverityLevel::TRACE);

  logger->log(SeverityLevel::TRACE,
      "However, you can change logging level at runtime!");

  logger->log(SeverityLevel::ERROR, "Some error message with arg: {}", 1);
  logger->log(
      SeverityLevel::WARNING, "Easy padding in numbers like {:08d}", 12);
  logger->log(SeverityLevel::CRITICAL,
      "Support for int: {0:d};  hex: {0:x};  oct: {0:o}; bin: {0:b}",
      42);
  logger->log(SeverityLevel::INFO, "Support for floats {:03.2f}", 1.23456);
  logger->log(
      SeverityLevel::INFO, "Positional args are {1} {0}..", "too", "supported");
  logger->log(
      SeverityLevel::DEBUG, "things can be {:>30}", "right aligned as well!");

  logger->log(SeverityLevel::INFO, "Logging inside classes: ");
  auto example = ExampleLogableClass();
  TestRAIIClass test(10);

  logger->log(SeverityLevel::INFO, "Logging after the logable object cleanup.");

  LoggerManager::configure(">>>>>>>>> %H:%M:%S %z %n %^ %v %$ <<<<<<<<<");
  logger->log(SeverityLevel::INFO,
      "We can even change global logging pattern at runtime!");
  test.doStuff();

  exit(EXIT_SUCCESS);
}
