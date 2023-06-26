#include "Logger.hpp"

#include <stdexcept>

using namespace HaSLI;
using namespace std;

string HaSLI::toString(SeverityLevel level) {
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
  case SeverityLevel::WARNING: {
    return "warning";
  }
  case SeverityLevel::ERROR: {
    return "error";
  }
  case SeverityLevel::CRITICAL: {
    return "critical";
  }
  case SeverityLevel::OFF:
  default: {
    return "off";
  }
  }
}

// NOLINTNEXTLINE(modernize-pass-by-value)
Logger::Logger(const string& name, Deregistrator deregistrator)
    : name_(name), deregistrate_(deregistrator) {}

Logger::~Logger() { deregister(); }

string Logger::getName() const { return name_; }

void Logger::deregister() { deregistrate_(name_); }

void Logger::configure(SeverityLevel) {
  throw runtime_error("Called base implementation of Logger::configure");
}

void Logger::log(SeverityLevel, const string&) const {
  throw runtime_error("Called base implementation of Logger::log");
}

void Logger::flush() const {
  throw runtime_error("Called base implementation of Logger::flush");
}

void Logger::critical(const string& message) const {
  log(SeverityLevel::CRITICAL, message);
}

void Logger::error(const string& message) const {
  log(SeverityLevel::ERROR, message);
}

void Logger::warning(const string& message) const {
  log(SeverityLevel::WARNING, message);
}

void Logger::info(const string& message) const {
  log(SeverityLevel::INFO, message);
}

void Logger::debug(const string& message) const {
  log(SeverityLevel::DEBUG, message);
}

void Logger::trace(const string& message) const {
  log(SeverityLevel::TRACE, message);
}
