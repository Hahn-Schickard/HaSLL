#include "LoggerRepository.hpp"

#include "ConfigSerializer.hpp"
#include "spdlog/async.h"
#include "spdlog/sinks/null_sink.h"
#include "spdlog/sinks/rotating_file_sink.h"
#include "spdlog/sinks/stdout_color_sinks.h"

#include <exception>
#include <iostream>

#ifdef __unix__
#include <sys/stat.h>
#include <unistd.h>
#define DIR_SPECIFIER "/"
#elif defined(_WIN32) || defined(WIN32)
#include <algorithm>
#include <cstdio>
#include <windows.h>
#define DIR_SPECIFIER "\\"
#endif

using namespace std;
using namespace spdlog;
using namespace HaSLL;

#ifdef ASYNC_LOGGING
mutex logger_Mx;
#endif

string formatPath(const char *file_path) {
#ifdef __unix__
  return string(file_path);
#elif defined(_WIN32) || defined(WIN32)
  string s = file_path;
  replace(s.begin(), s.end(), '/', '\\');
  return s;
#endif
}

bool isFile(const string &name) {
#ifdef __unix__
  struct stat buffer;
  return (stat(name.c_str(), &buffer) == 0);
#elif defined(_WIN32) || defined(WIN32)
  if (FILE *file = fopen(name.c_str(), "r")) {
    fclose(file);
    return true;
  } else {
    return false;
  }
#endif
}

void createDirectory(const string &dir_path) {
  if (!isFile(dir_path) && dir_path != "." && dir_path.length() != 0) {
#ifdef __unix__
    if (mkdir(dir_path.c_str(), 0755) == -1) {
      throw runtime_error("Failed creating directory: " + string(dir_path));
    }
#elif defined(_WIN32) || defined(WIN32)
    if (!CreateDirectory(dir_path.c_str(), NULL)) {
      throw runtime_error("Failed creating directory: " + string(dir_path));
    }
#endif
  }
}

void createDirectoryTree(const string &full_path) {
  size_t current_position = 0;

  while (current_position != string::npos) {
    current_position = full_path.find('/', current_position + 1);
    createDirectory(full_path.substr(0, current_position));
  }
}

LoggerRepository::LoggerRepository(const Configuration *config) {
  if (config) {
    try {
      string directory_path = config->getLogfilePath();
      createDirectoryTree(formatPath(directory_path.c_str()));
      string filename = formatPath(directory_path.c_str()) + DIR_SPECIFIER +
                        config->getLogfileName();

#ifdef ASYNC_LOGGING
      spdlog::init_thread_pool(config->getQueueSize(),
                               config->getThreadCount());
      sinks_.push_back(make_shared<sinks::rotating_file_sink_mt>(
          filename, config->getFileSize(), config->getFileCount(), true));
      if (config->logToSTD()) {
        sinks_.push_back(make_shared<sinks::stdout_color_sink_mt>());
      }
      if (config->getFlushPeriod() != -1) {
        spdlog::flush_every(chrono::seconds(config->getFlushPeriod()));
      }
#else
      sinks_.push_back(make_shared<sinks::rotating_file_sink_st>(
          filename, config->getFileSize(), config->getFileCount(), true));
      if (config->logToSTD()) {
        sinks_.push_back(make_shared<sinks::stdout_color_sink_st>());
      }
#endif
      configure(config->getLoggingLevel(), config->getLoggingPattern());
    } catch (exception const &e) {
      throw runtime_error(e.what());
    }
  } else {
    throw invalid_argument("Repository Configuration is not set.");
  }
}

LoggerRepository::~LoggerRepository() { shutdown(); }

LoggerRepository &LoggerRepository::getInstance() { return getInstanceImpl(); }

LoggerRepository &
LoggerRepository::getInstanceImpl(const Configuration *configuration) {
  static LoggerRepository instance{configuration};
  return instance;
}

void LoggerRepository::initialise(Configuration configuration) {
  getInstanceImpl(&configuration);
}

void LoggerRepository::initialise(const std::string &filepath) {
  auto configuration = deserializeConfig(filepath);
  getInstanceImpl(&configuration);
}

shared_ptr<Logger> LoggerRepository::registerLoger(const string &logger_name) {
  shared_ptr<Logger> logger;
  if (!sinks_.empty()) {
    logger = make_shared<Logger>(sinks_, logger_name);
    logger->configure(global_level_);
    loggers_.insert(make_pair(logger_name, logger));
  }
  return logger;
}

void LoggerRepository::deregisterLoger(const string &logger_name) {
  loggers_.erase(logger_name);
}

shared_ptr<Logger> LoggerRepository::getLogger(const string &logger_name) {
#ifdef ASYNC_LOGGING
  shared_ptr<Logger> logger;
  lock_guard<mutex> guard(logger_Mx);
#endif
  return getUnguardedLogger(logger_name);
}

shared_ptr<Logger>
LoggerRepository::getUnguardedLogger(const string &logger_name) {
  shared_ptr<Logger> logger;
  if (loggers_.find(logger_name) != loggers_.end()) {
    logger = loggers_.at(logger_name);
  }
  return logger;
}

void LoggerRepository::registerSink(shared_ptr<spdlog::sinks::sink> sink) {
#ifdef ASYNC_LOGGING
  lock_guard<mutex> guard(logger_Mx);
#endif
  sinks_.push_back(sink);

  for (auto logger : loggers_) {
    logger.second->addSink(sink);
  }
}

void LoggerRepository::deregisterSink(shared_ptr<spdlog::sinks::sink> sink) {
#ifdef ASYNC_LOGGING
  lock_guard<mutex> guard(logger_Mx);
#endif
  vector<spdlog::sink_ptr>::iterator index =
      find(sinks_.begin(), sinks_.end(), sink);
  if (index != sinks_.end()) {
    sinks_.erase(index);
  }

  for (auto logger : loggers_) {
    logger.second->removeSink(sink);
  }
}

void LoggerRepository::configure(SeverityLevel level,
                                 const string &logging_pattern) {
#ifdef ASYNC_LOGGING
  lock_guard<mutex> guard(logger_Mx);
#endif
  configureUnguarded(level);
  if (!logging_pattern.empty()) {
    configureUnguardedPattern(logging_pattern);
  }
}

void LoggerRepository::configurePattern(const string &logging_pattern) {
#ifdef ASYNC_LOGGING
  lock_guard<mutex> guard(logger_Mx);
#endif
  configureUnguardedPattern(logging_pattern);
}

void LoggerRepository::configureUnguardedPattern(
    const string &logging_pattern) {
  if (previous_pattern_ != logging_pattern) {
    for (auto &sink : sinks_) {
      sink->set_pattern(logging_pattern);
    }
  }
}

void LoggerRepository::configureUnguarded(SeverityLevel level) {
  global_level_ = level;
  // NOLINTNEXTLINE
  for (auto logger_pair : loggers_) {
    logger_pair.second->configure(global_level_);
  }
#ifdef ASYNC_LOGGING
#undef SPDLOG_ACTIVE_LEVEL
#define SPDLOG_ACTIVE_LEVEL getSPDLogLevel(level);
#endif
}

vector<shared_ptr<sinks::sink>> LoggerRepository::sinks_;             // NOLINT
unordered_map<string, shared_ptr<Logger>> LoggerRepository::loggers_; // NOLINT
SeverityLevel LoggerRepository::global_level_ = SeverityLevel::DEBUG; // NOLINT
string LoggerRepository::previous_pattern_;                           // NOLINT