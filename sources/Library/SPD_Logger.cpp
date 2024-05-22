#include "SPD_Logger.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <vector>

#ifdef ASYNC_LOGGING
#include "spdlog/async.h"
#include <mutex>
std::mutex logger_mutex;
#endif

using namespace std;
using namespace spdlog;
using namespace HaSLL;
using namespace HaSLI;

// NOLINTNEXTLINE(performance-unnecessary-value-param)
vector<SPD_Logger::SinkPtr> mapToVector(
    const unordered_map<size_t, SPD_Logger::SinkPtr>& sinks_map) {
  vector<SPD_Logger::SinkPtr> result;
  transform(sinks_map.begin(),
      sinks_map.end(),
      std::back_inserter(result),
      [](const auto& iter) { return iter.second; });
  return result;
}

SPD_Logger::SPD_Logger(const string& name,
    Logger::Deregistrator deregistrator,
    const unordered_map<size_t, SinkPtr>& sinks_map)
    : Logger(name, deregistrator) {
  auto logger_name = getName();
  auto sinks = mapToVector(sinks_map);
#ifdef ASYNC_LOGGING
  logger_ = make_shared<async_logger>(logger_name,
      begin(sinks),
      end(sinks),
      thread_pool(),
      async_overflow_policy::block);
#else
  logger_ = make_shared<logger>(logger_name, begin(sinks), end(sinks));
#endif
  try {
    register_logger(logger_);
  } catch (spdlog_ex const& e) {
    cerr << e.what() << endl;
  }
}

SPD_Logger::~SPD_Logger() {
  try {
    logger_->info("Logger is deregistering");
    logger_->flush();
    spdlog::drop(getName());
  } catch (...) {
    // do not let any errors propagate out of the dtor
  }
}

void SPD_Logger::setLevel(SeverityLevel level) {
  try {
    logger_->set_level(getLoggingLevel(level));
  } catch (...) {
    throw_with_nested(
        runtime_error("Could not set logging level for spd logger"));
  }
}

void SPD_Logger::log(SeverityLevel level, const string& message) const {
  try {
    logger_->log(getLoggingLevel(level), message);
  } catch (...) {
    throw_with_nested(
        runtime_error("Logger implementation failed to log a message"));
  }
}

void SPD_Logger::flush() const {
  try {
    logger_->flush();
  } catch (...) {
    throw_with_nested(
        runtime_error("Logger implementation failed to flush all messages"));
  }
}

void SPD_Logger::addSink(const SinkPtr& sink) {
#ifdef ASYNC_LOGGING
  lock_guard<mutex> guard(logger_mutex);
#endif
  logger_->sinks().push_back(sink);
}

void SPD_Logger::removeSink(const SinkPtr& sink) {
#ifdef ASYNC_LOGGING
  lock_guard<mutex> guard(logger_mutex);
#endif
  auto index = find(logger_->sinks().begin(), logger_->sinks().end(), sink);
  if (index != logger_->sinks().end()) {
    logger_->sinks().erase(index);
  }
}
