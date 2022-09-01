#include "SPD_Logger.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

#ifdef ASYNC_LOGGING
#include <mutex>
std::mutex logger_mutex;
#endif

using namespace std;
using namespace spdlog;
using namespace HaSLL;
using namespace HaSLI;

SPD_Logger::SPD_Logger(const string& name,
    Logger::Deregistrator deregistrator,
    vector<shared_ptr<sinks::sink>> sinks)
    : Logger(name, move(deregistrator)) {
#ifdef ASYNC_LOGGING
  logger_ = make_shared<async_logger>(getName(),
      begin(sinks),
      end(sinks),
      thread_pool(),
      async_overflow_policy::block);
#else
  logger_ = make_shared<SPD_Logger>(getName(), begin(sinks), end(sinks));
#endif
  try {
    register_logger(logger_);
  } catch (spdlog_ex const& e) {
    cerr << e.what() << endl;
  }
}

SPD_Logger::~SPD_Logger() { info("Logger is deregistering"); }

void SPD_Logger::configure(SeverityLevel level) {
  logger_->set_level(getLoggingLevel(level));
}

void SPD_Logger::log(SeverityLevel level, const string& message) {
  logger_->log(getLoggingLevel(level), message);
}

void SPD_Logger::flush() { logger_->flush(); }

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
