#include "Logger.hpp"

#include <exception>
#include <iostream>

using namespace std;
using namespace spdlog;
using namespace HaSLL;

Logger::Logger(vector<shared_ptr<sinks::sink>> sinks,
               const string &logger_name) {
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
#ifdef USE_SOURCE_FILE_NFO
  SPDLOG_LOGGER_CALL(logger_, getSPDLogLevel(level), message);
#else
  logger_->log(getSPDLogLevel(level), message);
#endif
}
