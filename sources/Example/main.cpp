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

void printException(const exception& e, size_t level = 0) {
  cerr << string(level, ' ') << "Exception: " << e.what() << endl;
  try {
    rethrow_if_nested(e);
  } catch (const exception& nested_exception) {
    printException(nested_exception, level + 1);
  } catch (...) {
    cerr << "Caught an unhandled exception" << endl;
  }
}

int main() {
  try {
    LoggerManager::initialise(makeDefaultRepository("exampleConfig.json"));
    auto logger = LoggerManager::registerLogger("Main");
    queue<ExampleInterfacePtr> examples_queue;

    try {
      logger->info("Example showcase started!");

      examples_queue.push(make_shared<Simple_Example>());
      examples_queue.push(make_shared<LoggedInClass_Example>());
      examples_queue.push(make_shared<RAII_Example>());
      examples_queue.push(make_shared<GlobalPattern_Example>(logger));
      examples_queue.push(make_shared<CustomSink_Example>("[%H:%M:%S:%e] %v"));

      logger->log(SeverityLevel::Critical,
          "Welcome to a frontend library for the spdlog! Logging library "
          "for most of your needs (^-°)");
      logger->log(SeverityLevel::Info,
          "This binary showcases various uses for this library. Each "
          "example is separated into its own unit to provide a simple to "
          "understand and structured explanation.");

      for (; !examples_queue.empty(); examples_queue.pop()) {
        auto example = examples_queue.front();
        example->run();
        example.reset();
      }

      logger->info("No more examples left!");
      logger->critical("Time to say Goodbye!");
    } catch (const exception& ex) {
      printException(ex);
    }

    LoggerManager::terminate();
    cout << "Logger Repository destroyed" << endl;
    exit(EXIT_SUCCESS);
  } catch (const exception& ex) {
    printException(ex);
    exit(EXIT_FAILURE);
  } catch (...) {
    cerr << "Unknown error occurred during program execution." << endl;
    exit(EXIT_FAILURE);
  }
}
