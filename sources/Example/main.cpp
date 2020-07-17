#include "LoggerRepository.hpp"

#include "ConfigSerializer.hpp"
#include "CustomSink_Example.hpp"
#include "GlobalPattern_Example.hpp"
#include "LogedInClass_Example.hpp"
#include "RAII_Example.hpp"
#include "Simple_Example.hpp"

#include <iostream>
#include <memory>
#include <queue>

using namespace std;
using namespace HaSLL;

string levelToString(SeverityLevel level) {
  switch (level) {
  case SeverityLevel::TRACE: {
    return "trace";
  }
  case SeverityLevel::DEBUG: {
    return "debug";
  }
  case SeverityLevel::INFO: {
    return "info";
  }
  case SeverityLevel::WARNNING: {
    return "warning";
  }
  case SeverityLevel::ERROR: {
    return "error";
  }
  case SeverityLevel::CRITICAL: {
    return "critical";
  }
  case SeverityLevel::OFF:
  default: { return "off"; }
  }
}

string getConfigAsString() {
  auto config = deserializeConfig("exampleConfig.json");
  return fmt::format(
      "logfile name: {}\n logfile path: {}\n message pattern : {}\n logging "
      "level : {}\n Log to "
      "standard output : {}\n Mesage queue size : {}\n Thread count : {}\n Max "
      "logfile count : {}\n Max logfile size : {}\n Message flush period : "
      "{}\n",
      config.getLogfileName(), config.getLogfilePath(),
      config.getLoggingPattern(), levelToString(config.getLoggingLevel()),
      config.logToSTD() == true ? "true" : "false", config.getQueueSize(),
      config.getThreadCount(), config.getFileCount(), config.getFileSize(),
      config.getFlushPeriod());
}

int main() {
  LoggerRepository::initialise("exampleConfig.json");
  auto logger = LoggerRepository::getInstance().registerLoger("Main");
  queue<shared_ptr<ExampleInterface>> examples_queue;

  examples_queue.push(make_shared<CustomSink_Example>("[%H:%M:%S:%e] %v"));
  examples_queue.push(make_shared<Simple_Example>());
  examples_queue.push(make_shared<LogedInClass_Example>());
  examples_queue.push(make_shared<RAII_Example>());
  examples_queue.push(make_shared<GlobalPattern_Example>(logger));

  logger->log(SeverityLevel::CRITICAL,
              "Welcome to a frontend library for the spdlog! Logging library "
              "for most of your needs (^-°)");
  logger->log(SeverityLevel::INFO,
              "This binary shwocases various uses for this library. Each "
              "example is seperated into its own unit to provide a simple to "
              "understand and structured explanation.");
  logger->log(SeverityLevel::DEBUG,
              "This showcase uses a configuration file at: {} with the "
              "following settings: \n {}",
              CONFIG_PATH, getConfigAsString());

  while (!examples_queue.empty()) {
    auto example = examples_queue.front();
    examples_queue.pop();
    example->run();
  }

  exit(EXIT_SUCCESS);
}
