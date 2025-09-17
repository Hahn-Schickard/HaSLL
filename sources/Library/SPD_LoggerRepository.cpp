#include "SPD_LoggerRepository.hpp"
#include "SPD_ConfigSerializer.hpp"
#include "SPD_Sink.hpp"

#include "spdlog/sinks/null_sink.h"
#include "spdlog/sinks/rotating_file_sink.h"
#include "spdlog/sinks/stdout_color_sinks.h"

#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string_view>

#ifdef ASYNC_LOGGING
#include "spdlog/async.h"
#endif

#ifdef __unix__
#include <sys/stat.h>
#include <unistd.h>
constexpr std::string_view DIR_SPECIFIER = "/";
#elif defined(_WIN32) || defined(WIN32)
#include <algorithm>
#include <cstdio>
#include <windows.h>
constexpr std::string_view DIR_SPECIFIER = "\\";
#endif

using namespace std;
using namespace spdlog;
using namespace HaSLL;

string formatPath(const char* file_path) {
#ifdef __unix__
  return string(file_path);
#elif defined(_WIN32) || defined(WIN32)
  string s = file_path;
  replace(s.begin(), s.end(), '/', '\\');
  return s;
#endif
}

filesystem::path executableLocation() {
  string path_string;
#ifdef __unix__
  path_string = "/proc/self/exe";
#elif defined(_WIN32) || defined(WIN32)
  char exe_path[MAX_PATH];
  GetModuleFileNameA(NULL, exe_path, MAX_PATH);
  path_string = string(exe_path);
#endif
  return filesystem::canonical(path_string).parent_path();
}

void checkErrorCode(const string& action, const error_code& error_code) {
  if (error_code) {
    throw runtime_error(action + " returned an error: " + error_code.message());
  }
}

filesystem::path createDirectoryTree(const string& path_string) {
  filesystem::path path(path_string);
  if (path.is_relative()) {
    path = executableLocation() / path;
  }

  if (!is_directory(path)) {
    error_code error_code;
    if (create_directory(path, error_code)) {
      checkErrorCode("Creating directory " + path.string(), error_code);
      permissions(path, filesystem::perms::all, error_code);
      checkErrorCode("Setting permissions for " + path.string(), error_code);
    } else {
      throw runtime_error("Could not create directory " + path.string());
    }
  }
  return path;
}

SPD_LoggerRepository::SPD_LoggerRepository(const SPD_Configuration& config) {
  try {
    auto logdir_location = createDirectoryTree(config.getLogfilePath());
    auto logfile_location = logdir_location / config.getLogfileName();

#ifdef ASYNC_LOGGING
    spdlog::init_thread_pool(config.getQueueSize(), config.getThreadCount());
    sinks_.emplace(sinks_.size(),
        make_shared<sinks::rotating_file_sink_mt>(logfile_location.string(),
            config.getFileSize(),
            config.getFileCount(),
            true));
    if (config.logToSTD()) {
      sinks_.emplace(sinks_.size(), make_shared<sinks::stdout_color_sink_mt>());
    }
    if (config.getFlushPeriod() != -1) {
      spdlog::flush_every(chrono::seconds(config.getFlushPeriod()));
    }
#else
    sinks_.emplace(sinks_.size(),
        make_shared<sinks::rotating_file_sink_st>(logfile_location.string(),
            config.getFileSize(),
            config.getFileCount(),
            true));
    if (config.logToSTD()) {
      sinks_.emplace(sinks_.size(), make_shared<sinks::stdout_color_sink_st>());
    }
#endif
    global_level_ = config.getLoggingLevel();
    spdlog::set_level(getLoggingLevel(global_level_));
    spdlog::set_pattern(config.getLoggingPattern());
  } catch (const exception& e) {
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
    spdlog::drop_all();
    spdlog::shutdown();
    custom_sinks_.clear();
  } catch (...) { // NOLINT(bugprone-empty-catch)
    // something bad happened, most likely a segfault
    // It usually occurs on windows machines for spdlog library
    // Possible cause for this might be that
    // std::condition_variable::notify_one() does not exist for threads that are
    // already joined as mention in https://github.com/gabime/spdlog/issues/2406
    // This issue should not happen, because spdlog::shutdown() is called by
    // LoggerManager::terminate() which is done before exiting main(), but
    // windows is weird and this still happens
  }
}

SPD_LoggerPtr SPD_LoggerRepository::makeLogger(
    const string& name, const Logger::Deregistrator& deregistrator) {
  return make_shared<SPD_Logger>(name, deregistrator, sinks_);
}

LoggerPtr SPD_LoggerRepository::registerLogger(
    const string& logger_name, const Logger::Deregistrator& deregistrator) {
  auto it = loggers_.find(logger_name);
  if (it == loggers_.end()) {
    auto logger = makeLogger(logger_name, deregistrator);
    logger->setLevel(global_level_);
    loggers_.emplace(logger_name, SPD_LoggerWeakPtr(logger));
    return logger;
  } else {
    if (auto found = it->second.lock()) {
      return found;
    } else {
      // for some reason previous logger ptr has expired, rebuild it
      auto logger = makeLogger(logger_name, deregistrator);
      logger->setLevel(global_level_);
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
  scoped_lock guard(mx_);
  if (loggers_.erase(logger_name) == 0) {
    throw out_of_range("Failed to deregister logger. SPD Logger " +
        logger_name + " does not exist");
  }
}

size_t SPD_LoggerRepository::addSink(const SinkInterfacePtr& sink) {
  scoped_lock guard(sink_mx_);

#ifdef ASYNC_LOGGING
  auto spd_sink = std::make_shared<SPD_Sink_mt>(sink->pattern(),
      bind(&SinkInterface::sink_it,
          sink.get(),
          placeholders::_1,
          placeholders::_2),
      bind(&SinkInterface::flush_it, sink.get()));
#else
  auto spd_sink = std::make_shared<SPD_Sink_st>(sink->pattern(),
      bind(&SinkInterface::sink_it,
          sink.get(),
          placeholders::_1,
          placeholders::_2),
      bind(&SinkInterface::flush_it, sink.get()));
#endif
  auto index = sinks_.size();
  sinks_.emplace(index, spd_sink);
  custom_sinks_.emplace(index, move(sink));

  for (const auto& logger_pair : loggers_) {
    if (auto logger = logger_pair.second.lock()) {
      logger->addSink(spd_sink);
    }
  }

  return index;
}

void SPD_LoggerRepository::removeSink(size_t sink_id) {
  scoped_lock guard(sink_mx_);
  if (auto index = sinks_.find(sink_id); index != sinks_.end()) {
    auto sink = index->second;
    for (const auto& logger_pair : loggers_) {
      if (auto logger = logger_pair.second.lock()) {
        logger->removeSink(sink);
      }
    }
    sinks_.erase(index);
  } else {
    throw out_of_range("Failed to remove sink. SPD Sink " + to_string(sink_id) +
        " does not exist");
  }
}

LoggerPtr SPD_LoggerRepository::getLogger(const string& logger_name) {
  scoped_lock guard(mx_);
  if (loggers_.find(logger_name) != loggers_.end()) {
    if (auto logger = loggers_.at(logger_name).lock()) {
      return logger;
    } else {
      throw logic_error("Failed to obtain logger. SPD Logger " + logger_name +
          ". Is already destroyed.");
    }
  } else {
    throw out_of_range("Failed to obtain logger. SPD Logger " + logger_name +
        " does not exist");
  }
}

SPD_LoggerRepository::LoggerMap SPD_LoggerRepository::getLoggers() {
  scoped_lock guard(mx_);
  SPD_LoggerRepository::LoggerMap result;
  for (const auto& [name, logger] : loggers_) {
    result.emplace(name, logger);
  }
  return result;
}

void SPD_LoggerRepository::configure(SeverityLevel level) {
  global_level_ = level;
  spdlog::set_level(getLoggingLevel(global_level_));
#ifdef ASYNC_LOGGING
#undef SPDLOG_ACTIVE_LEVEL
#define SPDLOG_ACTIVE_LEVEL getLoggingLevel(level);
#endif
}

void SPD_LoggerRepository::configure(const string& msg_format) {
  spdlog::set_pattern(msg_format);
}

void SPD_LoggerRepository::configure(
    SeverityLevel level, const std::string& msg_format) {
  configure(level);
  configure(msg_format);
}

LoggerRepoPtr HaSLL::makeDefaultRepository() {
  return make_unique<SPD_LoggerRepository>();
}

LoggerRepoPtr HaSLL::makeDefaultRepository(const std::string& config_filepath) {
  return make_unique<SPD_LoggerRepository>(config_filepath);
}