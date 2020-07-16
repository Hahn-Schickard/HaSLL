#include "LoggerRepository.hpp"

#include <typeinfo>

using namespace std;
using namespace HaSLL;

class TestRAIIClass {
public:
  TestRAIIClass(int variable)
      : logger_(LoggerRepository::getInstance().registerTypedLoger(this)),
        variable_(variable) {
    logger_->log(
        SeverityLevel::INFO,
        "You can also use templated "
        "LoggerRepository::getInstance().registerTypedLoger(this) call to get "
        "the "
        "name!");
  }

  ~TestRAIIClass() {
    logger_->log(SeverityLevel::TRACE,
                 "You can also expliciltly clean up your logger!");
    LoggerRepository::getInstance().deregisterLoger(logger_->getName());
  }

  TestRAIIClass(const TestRAIIClass &) = delete;
  TestRAIIClass &operator=(TestRAIIClass &) = delete;

  void doStuff() {
    logger_->log(SeverityLevel::INFO, "Some stuff was done {} times!",
                 variable_);
  }

private:
  shared_ptr<Logger> logger_;
  int variable_;
};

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
                 string(__func__));
    logger_->log(
        SeverityLevel::INFO,
        "You can also use LoggerRepository::getInstance().getTypeName(this) "
        "as a more generic method to get the typename: {}",
        LoggerRepository::getInstance().getTypeName(this));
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
  LoggerRepository::initialise(Configuration{
      "./log", "logfile.log", "[%Y-%m-%d-%H:%M:%S:%F %z][%n]%^[%l]: %v%$",
      SeverityLevel::DEBUG, false, 1192, 1, 25, 100, -1});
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
  logger->log(SeverityLevel::DEBUG, "things can be {:>30}",
              "right aligned as well!");

  logger->log(SeverityLevel::INFO, "Logging inside classes: ");
  ExampleLogableClass example = ExampleLogableClass();
  TestRAIIClass test(10);

  logger->log(SeverityLevel::INFO, "Logging after the logable object cleanup.");

  LoggerRepository::getInstance().configurePattern(
      ">>>>>>>>> %H:%M:%S %z %^ %v %$ <<<<<<<<<");
  logger->log(SeverityLevel::INFO,
              "We can even change global logging pattern at runtime!");
  test.doStuff();

  exit(EXIT_SUCCESS);
}
