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

void LoggerRepoInterface::configure(const string&) {
  throw runtime_error("Called base implementation of "
                      "LoggerRepoInterface::configure(const string&)");
}

void LoggerRepoInterface::configure(SeverityLevel) {
  throw runtime_error("Called base implementation of "
                      "LoggerRepoInterface::configure(SeverityLevel)");
}

void LoggerRepoInterface::configure(SeverityLevel level, const string& format) {
  configure(level);
  configure(format);
}