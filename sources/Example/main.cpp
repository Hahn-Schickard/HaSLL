#include "SPD_LoggerRepository.hpp"

#include "SPD_ConfigSerializer.hpp"

#include "CustomSink_Example.hpp"
#include "GlobalPattern_Example.hpp"
#include "LogedInClass_Example.hpp"
#include "RAII_Example.hpp"
#include "Simple_Example.hpp"

#include <exception>
#include <iostream>
#include <memory>
#include <queue>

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

string getConfigAsString() {
  auto config = deserializeConfig("exampleConfig.json");
  return fmt::format(
      "logfile name: {}\n logfile path: {}\n message pattern : {}\n logging "
      "level : {}\n Log to "
      "standard output : {}\n Message queue size : {}\n Thread count : {}\n "
      "Max "
      "logfile count : {}\n Max logfile size : {}\n Message flush period : "
      "{}",
      config.getLogfileName(),
      config.getLogfilePath(),
      config.getLoggingPattern(),
      toString(config.getLoggingLevel()),
      config.logToSTD() ? "true" : "false",
      config.getQueueSize(),
      config.getThreadCount(),
      config.getFileCount(),
      config.getFileSize(),
      config.getFlushPeriod());
}

int main() {
  try {
    auto logger_repo = make_shared<SPD_LoggerRepository>("exampleConfig.json");
    LoggerManager::initialise(logger_repo);
    auto logger = LoggerManager::registerLogger("Main");
    queue<ExampleInterfacePtr> examples_queue;

    try {
      logger->info("Example showcase started!");

      examples_queue.push(make_shared<Simple_Example>());
      examples_queue.push(make_shared<LoggedInClass_Example>());
      examples_queue.push(make_shared<RAII_Example>());
      examples_queue.push(make_shared<GlobalPattern_Example>(logger));
      examples_queue.push(
          make_shared<CustomSink_Example>(logger_repo, "[%H:%M:%S:%e] %v"));

      logger->log(SeverityLevel::CRITICAL,
          "Welcome to a frontend library for the spdlog! Logging library "
          "for most of your needs (^-°)");
      logger->log(SeverityLevel::INFO,
          "This binary showcases various uses for this library. Each "
          "example is separated into its own unit to provide a simple to "
          "understand and structured explanation.");
      logger->log(SeverityLevel::DEBUG,
          "This showcase uses a configuration file at: {} with the "
          "following settings: \n {}",
          CONFIG_PATH,
          getConfigAsString());

      while (!examples_queue.empty()) {
        auto example = examples_queue.front();
        examples_queue.pop();
        example->run();
      }

      logger->info("No more examples left!");
      logger->critical("Time to say Goodbye!");
    } catch (const exception& ex) {
      printException(ex);
    }

    LoggerManager::terminate();
    exit(EXIT_SUCCESS);
  } catch (const exception& ex) {
    printException(ex);
    exit(EXIT_FAILURE);
  } catch (...) {
    cerr << "Unknown error occurred during program execution." << endl;
    exit(EXIT_FAILURE);
  }
}
