#include "SPD_Logger.hpp"

#include <algorithm>
#include <stdexcept>
#include <vector>

using namespace std;
using namespace spdlog;
using namespace HaSLL;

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
    const Logger::Deregistrator& deregistrator,
    const unordered_map<size_t, SinkPtr>& sinks_map)
    : Logger(name, deregistrator) {
  auto logger_name = getName();
  auto sinks = mapToVector(sinks_map);
  shared_ptr<spdlog::logger> logger;
#ifdef ASYNC_LOGGING
  logger = make_shared<async_logger>(logger_name,
      begin(sinks),
      end(sinks),
      thread_pool(),
      async_overflow_policy::block);
#else
  logger = make_shared<spdlog::logger>(logger_name, begin(sinks), end(sinks));
#endif
  register_logger(logger);
  logger_ = logger;
  logger.reset();
}

SPD_Logger::~SPD_Logger() {
  try {
    if (auto logger = logger_.lock()) {
      logger->info("Logger is deregistering");
      logger->flush();
    }
    spdlog::drop(getName());
  } catch (...) { // NOLINT(bugprone-empty-catch)
    // do not let any errors propagate out of the dtor
  }
}

void SPD_Logger::setLevel(SeverityLevel level) {
  try {
    if (auto logger = logger_.lock()) {
      logger->set_level(getLoggingLevel(level));
    } else {
      throw runtime_error("Could not change logging level for Logger " +
          getName() + ". Internal SPD logger does not exist");
    }
  } catch (...) {
    throw_with_nested(
        runtime_error("Could not set logging level for spd logger"));
  }
}

void SPD_Logger::log(SeverityLevel level, const string& message) const {
#ifdef ASYNC_LOGGING
  ReadLock guard(mx_);
#endif
  try {
    if (auto logger = logger_.lock()) {
      logger->log(getLoggingLevel(level), message);
    } else {
      throw runtime_error("Could not log a message to Logger " + getName() +
          ". Internal SPD logger does not exist");
    }
  } catch (...) {
    throw_with_nested(
        runtime_error("Logger implementation failed to log a message"));
  }
}

void SPD_Logger::flush() const {
#ifdef ASYNC_LOGGING
  ReadLock guard(mx_);
#endif
  try {
    if (auto logger = logger_.lock()) {
      logger->flush();
    } else {
      throw runtime_error("Could not flush Logger " + getName() +
          ". Internal SPD logger does not exist");
    }
  } catch (...) {
    throw_with_nested(
        runtime_error("Logger implementation failed to flush all messages"));
  }
}

void SPD_Logger::addSink(const SinkPtr& sink) {
#ifdef ASYNC_LOGGING
  WriteLock guard(mx_);
#endif
  if (auto logger = logger_.lock()) {
    logger->sinks().push_back(sink);
  } else {
    throw runtime_error("Could not add a sink to Logger " + getName() +
        ". Internal SPD logger does not exist");
  }
}

void SPD_Logger::removeSink(const SinkPtr& sink) {
#ifdef ASYNC_LOGGING
  WriteLock guard(mx_);
#endif
  if (auto logger = logger_.lock()) {
    auto index = find(logger->sinks().begin(), logger->sinks().end(), sink);
    if (index != logger->sinks().end()) {
      logger->sinks().erase(index);
    }
  } else {
    throw runtime_error("Could not remove a sink from Logger " + getName() +
        ". Internal SPD logger does not exist");
  }
}
