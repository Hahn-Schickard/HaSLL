#include "Logger.hpp"

#include <stdexcept>

using namespace HaSLL;
using namespace std;

// NOLINTNEXTLINE(modernize-pass-by-value)
Logger::Logger(const string& name, const Deregistrator& deregistrator)
    : name_(name), deregistrate_(deregistrator) {}

Logger::~Logger() { deregister(); }

string Logger::getName() const { return name_; }

void Logger::deregister() const { deregistrate_(name_); }

void Logger::setLevel(SeverityLevel) {
  throw runtime_error("Called base implementation of Logger::setLevel");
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
