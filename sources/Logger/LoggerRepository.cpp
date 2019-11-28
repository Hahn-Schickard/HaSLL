#include "LoggerRepository.hpp"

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
  if(FILE* file = fopen(name.c_str(), "r")) {
    fclose(file);
    return true;
  } else {
    return false;
  }
#endif
}

void createDirectory(const string& dir_path) {
  if(!isFile(dir_path) && dir_path != "." && dir_path.length() != 0) {
#ifdef __unix__
    if(mkdir(dir_path.c_str(), 0755) == -1) {
      throw runtime_error("Failed creating directory: " + string(dir_path));
    }
#elif defined(_WIN32) || defined(WIN32)
    if(!CreateDirectory(dir_path.c_str(), NULL)) {
      throw runtime_error("Failed crating directory: " + string(dir_path));
    }
#endif
  }
}

void createDirectoryTree(const string& full_path) {
  size_t current_position = 0;

  while(current_position != std::string::npos) {
    current_position = full_path.find('/', current_position + 1);
    createDirectory(full_path.substr(0, current_position));
  }
}

LoggerRepository& LoggerRepository::getInstance() {
  try {
    LoggerConfig config = deserializeConfig(CONFIG_PATH);
    static LoggerRepository instance(config);
    return instance;
  } catch(exception const& e) {
    cerr << "Could not instantiate logger repository due to runtime exception: "
         << endl
         << e.what() << endl;
    cerr << "Falling back to null logger!" << endl
         << "WARNING! All logs will be lost!" << endl;

    static LoggerRepository instance;
    return instance;
  }
}

shared_ptr<Logger> LoggerRepository::registerLoger(const string& logger_name) {
  shared_ptr<Logger> logger;
  if(!sinks_.empty()) {
    logger = make_shared<Logger>(sinks_, logger_name);
    logger->configure(global_level_);
    loggers_.insert(make_pair(logger_name, logger));
  }
  return logger;
}

shared_ptr<Logger> LoggerRepository::getLogger(const string& logger_name) {
#ifdef ASYNC_LOGGING
  shared_ptr<Logger> logger;
  lock_guard<mutex> lock(logger_Mx);
  logger = getUnguardedLogger(logger_name);
  return logger;
#else
  return getUnguardedLogger(logger_name);
#endif
}

shared_ptr<Logger> LoggerRepository::getUnguardedLogger(
    const string& logger_name) {
  shared_ptr<Logger> logger;
  if(loggers_.find(logger_name) != loggers_.end()) {
    logger = loggers_.at(logger_name);
  }
  return logger;
}

LoggerRepository::LoggerRepository(const LoggerConfig& config) {
  try {
    string directory_path = config.getLogfilePath();
    createDirectoryTree(formatPath(directory_path.c_str()));

#ifdef ASYNC_LOGGING
    spdlog::init_thread_pool(MESSAGE_QUEUE_SIZE, THREAD_COUNT);
    sinks_.push_back(make_shared<sinks::rotating_file_sink_mt>(
        directory_path + DIR_SPECIFIER + config.getLogfileName(),
        config.getFileSize(),
        config.getFileCount(),
        true));
    if(config.logToSTD()) {
      sinks_.push_back(make_shared<sinks::stdout_color_sink_mt>());
    }
#else
    sinks_.push_back(make_shared<sinks::rotating_file_sink_st>(
        filename, config.getFileSize(), config.getFileCount(), true));
    if(config.logToSTD()) {
      sinks_.push_back(make_shared<sinks::stdout_color_sink_st>());
    }
#endif
    configure(config.getLoggingLevel(), config.getLoggignPattern());
  } catch(exception const& e) {
    throw runtime_error(e.what());
  }
}

LoggerRepository::LoggerRepository(const std::string& logfile_path,
    const std::string& logfile_name,
    size_t max_logfile_size,
    size_t max_logfile_count) {
  try {
    createDirectoryTree(formatPath(logfile_path.c_str()));
    string filepath
        = formatPath(logfile_path.c_str()) + DIR_SPECIFIER + logfile_name;

#ifdef ASYNC_LOGGING
    spdlog::init_thread_pool(MESSAGE_QUEUE_SIZE, THREAD_COUNT);
    sinks_.push_back(make_shared<sinks::rotating_file_sink_mt>(
        filepath, max_logfile_size, max_logfile_count, true));
#else
    sinks_.push_back(make_shared<sinks::rotating_file_sink_st>(
        filepath, max_logfile_size, max_logfile_count, true));
#endif
    configure();
  } catch(exception const& e) {
    throw runtime_error(e.what());
  }
}

void LoggerRepository::configure(SeverityLevel level,
    const std::string& logging_pattern) {
#ifdef ASYNC_LOGGING
  lock_guard<mutex> lock(logger_Mx);
  configureUnguarded(level);
  configureUnguardedPattern(logging_pattern);
#else
  configureUnguarded(level);
  configureUnguardedPattern(logging_pattern);
#endif
}

void LoggerRepository::configurePattern(const std::string& logging_pattern) {
#ifdef ASYNC_LOGGING
  lock_guard<mutex> lock(logger_Mx);
  configureUnguardedPattern(logging_pattern);
#else
  configureUnguardedPattern(logging_pattern);
#endif
}

void LoggerRepository::configureUnguardedPattern(
    const std::string& logging_pattern) {
  if(previous_pattern_ != logging_pattern) {
    for(auto& sink : sinks_) {
      sink->set_pattern(logging_pattern);
    }
  }
}

void LoggerRepository::configureUnguarded(SeverityLevel level) {
  global_level_ = level;
  //NOLINTNEXTLINE
  for(auto logger_pair : loggers_) {
    logger_pair.second->configure(global_level_);
  }
#ifdef ASYNC_LOGGING
#undef SPDLOG_ACTIVE_LEVEL
#define SPDLOG_ACTIVE_LEVEL getSPDLogLevel(level);
#endif
}

LoggerRepository::LoggerRepository() {
  sinks_.push_back(make_shared<sinks::null_sink_st>());
}

LoggerRepository::~LoggerRepository() {
  shutdown();
}

vector<shared_ptr<sinks::sink>> LoggerRepository::sinks_;               //NOLINT
unordered_map<string, shared_ptr<Logger>> LoggerRepository::loggers_;   //NOLINT
SeverityLevel LoggerRepository::global_level_ = SeverityLevel::DEBUG;   //NOLINT
string LoggerRepository::previous_pattern_;                             //NOLINT