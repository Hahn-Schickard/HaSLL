#include "Logger.hpp"

#include <stdexcept>

using namespace HaSLI;
using namespace std;

string HaSLI::toString(SeverityLevel level) {
  switch (level) {
  case SeverityLevel::Trace: {
    return "trace";
  }
  case SeverityLevel::Debug: {
    return "debug";
  }
  case SeverityLevel::Info: {
    return "info";
  }
  case SeverityLevel::Warning: {
    return "warning";
  }
  case SeverityLevel::Error: {
    return "error";
  }
  case SeverityLevel::Critical: {
    return "critical";
  }
  case SeverityLevel::Off:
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
  log(SeverityLevel::Critical, message);
}

void Logger::error(const string& message) const {
  log(SeverityLevel::Error, message);
}

void Logger::warning(const string& message) const {
  log(SeverityLevel::Warning, message);
}

void Logger::info(const string& message) const {
  log(SeverityLevel::Info, message);
}

void Logger::debug(const string& message) const {
  log(SeverityLevel::Debug, message);
}

void Logger::trace(const string& message) const {
  log(SeverityLevel::Trace, message);
}
