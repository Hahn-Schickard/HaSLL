#include "SPD_LoggerRepository.hpp"
#include "SPD_ConfigSerializer.hpp"

#include "spdlog/sinks/null_sink.h"
#include "spdlog/sinks/rotating_file_sink.h"
#include "spdlog/sinks/stdout_color_sinks.h"

#include <iostream>
#include <stdexcept>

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
using namespace HaSLI;

#ifdef ASYNC_LOGGING
#include "spdlog/async.h"

#include <mutex>

mutex logger_Mx;
#endif

string formatPath(const char* file_path) {
#ifdef __unix__
  return string(file_path);
#elif defined(_WIN32) || defined(WIN32)
  string s = file_path;
  replace(s.begin(), s.end(), '/', '\\');
  return s;
#endif
}

bool isFile(const string& name) {
#ifdef __unix__
  struct stat buffer;
  return (stat(name.c_str(), &buffer) == 0);
#elif defined(_WIN32) || defined(WIN32)
  if (FILE* file = fopen(name.c_str(), "r")) {
    fclose(file);
    return true;
  } else {
    return false;
  }
#endif
}

static constexpr auto DIR_PERMISSIONS = 0755;

void createDirectory(const string& dir_path) {
  if (!isFile(dir_path) && dir_path != "." && dir_path.length() != 0) {
#ifdef __unix__
    if (mkdir(dir_path.c_str(), DIR_PERMISSIONS) == -1) {
      throw runtime_error("Failed creating directory: " + string(dir_path));
    }
#elif defined(_WIN32) || defined(WIN32)
    if (!CreateDirectory(dir_path.c_str(), NULL)) {
      throw runtime_error("Failed creating directory: " + string(dir_path));
    }
#endif
  }
}

void createDirectoryTree(const string& full_path) {
  size_t current_position = 0;

  while (current_position != string::npos) {
    current_position = full_path.find('/', current_position + 1);
    createDirectory(full_path.substr(0, current_position));
  }
}

SPD_LoggerRepository::SPD_LoggerRepository(const SPD_Configuration& config) {
  try {
    string directory_path = config.getLogfilePath();
    createDirectoryTree(formatPath(directory_path.c_str()));
    string filename = formatPath(directory_path.c_str()) + DIR_SPECIFIER +
        config.getLogfileName();

#ifdef ASYNC_LOGGING
    spdlog::init_thread_pool(config.getQueueSize(), config.getThreadCount());
    sinks_.push_back(make_shared<sinks::rotating_file_sink_mt>(
        filename, config.getFileSize(), config.getFileCount(), true));
    if (config.logToSTD()) {
      sinks_.push_back(make_shared<sinks::stdout_color_sink_mt>());
    }
    if (config.getFlushPeriod() != -1) {
      spdlog::flush_every(chrono::seconds(config.getFlushPeriod()));
    }
#else
    sinks_.push_back(make_shared<sinks::rotating_file_sink_st>(
        filename, config.getFileSize(), config.getFileCount(), true));
    if (config.logToSTD()) {
      sinks_.push_back(make_shared<sinks::stdout_color_sink_st>());
    }
#endif
    global_level_ = config.getLoggingLevel();
    spdlog::set_level(getLoggingLevel(global_level_));
    spdlog::set_pattern(config.getLoggingPattern());
  } catch (exception const& e) {
    throw runtime_error(e.what());
  }
}

SPD_LoggerRepository::SPD_LoggerRepository()
    : SPD_LoggerRepository(SPD_Configuration()) {}

SPD_LoggerRepository::SPD_LoggerRepository(const string& filepath)
    : SPD_LoggerRepository(deserializeConfig(filepath)) {}

SPD_LoggerRepository::~SPD_LoggerRepository() {
  try {
    loggers_.clear();
    sinks_.clear();
  } catch (...) {
    // do not let any error propagate out of the dtor
  }
}

SPD_LoggerPtr SPD_LoggerRepository::makeLogger(
    const string& name, Logger::Deregistrator deregistrator) {
#ifdef ASYNC_LOGGING
  return Threadsafe::MutexSharedPtr<SPD_Logger>::make(
      name, deregistrator, sinks_);
#else
  return make_shared<SPD_Logger>(name, deregistrator, sinks_);
#endif
}

LoggerPtr SPD_LoggerRepository::registerLogger(
    const string& logger_name, Logger::Deregistrator deregistrator) {
  auto it = loggers_.find(logger_name);
  if (it == loggers_.end()) {
    auto logger = makeLogger(logger_name, deregistrator);
    logger->configure(global_level_);
    loggers_.emplace(logger_name, SPD_LoggerWeakPtr(logger));
    return logger;
  } else {
    if (auto found = it->second.lock()) {
      return found;
    } else {
      // for some reason previous logger ptr has expired, rebuild it
      auto logger = makeLogger(logger_name, deregistrator);
      logger->configure(global_level_);
      loggers_.erase(logger_name);
      loggers_.emplace(logger_name, SPD_LoggerWeakPtr(logger));
      /*
       * For some reason using insert_or_assign causes:
       * SharedPtr__implementation.hpp:828:16: error: no viable constructor or
       * deduction guide for deduction of template arguments of
       * 'ScopedMultiAccessor'
       */
      // loggers_.insert_or_assign(logger_name, SPD_LoggerWeakPtr(logger));
      return logger;
    }
  }
}

void SPD_LoggerRepository::deregisterLogger(const string& logger_name) {
  auto erased = loggers_.erase(logger_name);
  if (erased == 0) {
    auto error_msg = "Failed to deregister SPD_Logger with name " +
        logger_name + " .It does not exist";
    throw out_of_range(error_msg);
  }
}

LoggerPtr SPD_LoggerRepository::getLogger(const string& logger_name) {
#ifdef ASYNC_LOGGING
  lock_guard<mutex> guard(logger_Mx);
#endif
  if (loggers_.find(logger_name) != loggers_.end()) {
    if (auto logger = loggers_.at(logger_name).lock()) {
      return logger;
    } else {
      auto error_msg =
          "SPD_Logger with name " + logger_name + " . Is already destroyed.";
      throw logic_error(error_msg);
    }
  } else {
    auto error_msg = "Could not get SPD_Logger with name " + logger_name +
        " .It does not exist";
    throw out_of_range(error_msg);
  }
}

SPD_LoggerRepository::LoggerMap SPD_LoggerRepository::getLoggers() {
#ifdef ASYNC_LOGGING
  lock_guard<mutex> guard(logger_Mx);
#endif
  SPD_LoggerRepository::LoggerMap result;
  for (const auto& logger_pair : loggers_) {
    result.emplace(logger_pair.first, logger_pair.second);
  }
  return result;
}

void SPD_LoggerRepository::registerSink(const SPD_Logger::SinkPtr& sink) {
#ifdef ASYNC_LOGGING
  lock_guard<mutex> guard(logger_Mx);
#endif
  sinks_.push_back(sink);

  for (const auto& logger_pair : loggers_) {
    if (auto logger = logger_pair.second.lock()) {
      logger->addSink(sink);
    }
  }
}

void SPD_LoggerRepository::deregisterSink(const SPD_Logger::SinkPtr& sink) {
#ifdef ASYNC_LOGGING
  lock_guard<mutex> guard(logger_Mx);
#endif
  auto index = find(sinks_.begin(), sinks_.end(), sink);
  if (index != sinks_.end()) {
    sinks_.erase(index);
  }

  for (const auto& logger_pair : loggers_) {
    if (auto logger = logger_pair.second.lock()) {
      logger->removeSink(sink);
    }
  }
}

void SPD_LoggerRepository::configure(SeverityLevel level) {
  global_level_ = level;
  spdlog::set_level(getLoggingLevel(global_level_));
#ifdef ASYNC_LOGGING
#undef SPDLOG_ACTIVE_LEVEL
#define SPDLOG_ACTIVE_LEVEL getLoggingLevel(level);
#endif
}

void SPD_LoggerRepository::configure(const string& logging_pattern) {
  spdlog::set_pattern(logging_pattern);
}
