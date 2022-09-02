#include "LoggerRepoInterface.hpp"

#include <stdexcept>

using namespace HaSLI;
using namespace std;

LoggerPtr LoggerRepoInterface::registerLogger(
    const std::string&, Logger::Deregistrator) { // NOLINT
  throw runtime_error(
      "Called base implementation of LoggerRepoInterface::registerLogger");
}

void LoggerRepoInterface::deregisterLogger(const std::string&) {
  // @attention This method MUST never throw since it is used in Logger dtor
}

LoggerPtr LoggerRepoInterface::getLogger(const std::string&) {
  throw runtime_error(
      "Called base implementation of LoggerRepoInterface::getLogger");
}

LoggerRepoInterface::LoggerMap LoggerRepoInterface::getLoggers() {
  throw runtime_error(
      "Called base implementation of LoggerRepoInterface::getLoggers");
}

void LoggerRepoInterface::configurePattern(const std::string&) {
  throw runtime_error(
      "Called base implementation of LoggerRepoInterface::configurePattern");
}

void LoggerRepoInterface::configureLevel(SeverityLevel) {
  throw runtime_error(
      "Called base implementation of LoggerRepoInterface::configureLevel");
}
