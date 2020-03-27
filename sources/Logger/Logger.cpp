#include "Logger.hpp"

#include <algorithm>
#include <exception>
#include <iostream>

#ifdef ASYNC_LOGGING
#include <mutex>
std::mutex logger_mutex;
#endif

using namespace std;
using namespace spdlog;
using namespace HaSLL;

Logger::Logger(vector<shared_ptr<sinks::sink>> sinks, const string &logger_name)
    : name_(logger_name) {
#ifdef ASYNC_LOGGING
  logger_ =
      make_shared<async_logger>(logger_name, begin(sinks), end(sinks),
                                thread_pool(), async_overflow_policy::block);
#else
  logger_ = make_shared<logger>(logger_name, begin(sinks), end(sinks));
#endif
  try {
    register_logger(logger_);
  } catch (spdlog_ex const &e) {
    cerr << e.what() << endl;
  }
}

void Logger::configure(SeverityLevel level) {
  logger_->set_level(getSPDLogLevel(level));
}

void Logger::log(SeverityLevel level, string_view_t message) {
  logger_->log(getSPDLogLevel(level), message);
}

string Logger::getName() { return name_; }

void Logger::flushMessages() { logger_->flush(); }

void Logger::addSink(std::shared_ptr<spdlog::sinks::sink> sink) {
#ifdef ASYNC_LOGGING
  std::lock_guard<std::mutex> guard(logger_mutex);
#endif
  logger_->sinks().push_back(sink);
}

void Logger::removeSink(shared_ptr<spdlog::sinks::sink> sink) {
#ifdef ASYNC_LOGGING
  std::lock_guard<std::mutex> guard(logger_mutex);
#endif
  vector<spdlog::sink_ptr>::iterator index =
      find(logger_->sinks().begin(), logger_->sinks().end(), sink);
  if (index != logger_->sinks().end()) {
    logger_->sinks().erase(index);
  }
}
