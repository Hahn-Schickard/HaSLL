#include "HaSLL/LoggerManager.hpp"
#include "HaSLL/SPD_LoggerRepository.hpp"

#include <exception>
#include <iostream>

using namespace std;
using namespace HaSLL;

struct Loggable  {
  Loggable() : logger_(LoggerManager::registerTypedLogger(this)) {}

  void run() {
    logger_->log(SeverityLevel::Debug, "Test class logging");
  }

private:
  LoggerPtr logger_;
};

int main() {
  try {
    LoggerManager::initialise(make_shared<SPD_LoggerRepository>());
    auto logger = LoggerManager::registerLogger("Main");

    logger->log(SeverityLevel::Info, "Test simple logger");
    logger->flush();

    // ensure that flush had enough time to print everything
    this_thread::sleep_for(10ms);

    LoggerManager::configure(">>>>>>>>> %H:%M:%S %z %n %^ %v %$ <<<<<<<<<");
    logger->log(SeverityLevel::Info, "Test configuration change");

    {
      auto logged_class = make_shared<Loggable>();
      logged_class->run();
    }

    LoggerManager::terminate();

    cout << "Integration test successful." << endl;
    exit(EXIT_SUCCESS);
  } catch (const exception& ex) {
    cerr << "Integration test failed due to exception: " << ex.what() << endl;
  }
}
