#include "LoggerRepository.hpp"
#include "spdlog/async.h"
#include "spdlog/sinks/null_sink.h"
#include "spdlog/sinks/rotating_file_sink.h"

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
      throw runtime_error("Failed crating directory: " + string(dir_path));
    }
#endif
  }
}

void createDirectoryTree(const string &full_path) {
  size_t current_position = 0;

  while (current_position != std::string::npos) {
    current_position = full_path.find('/', current_position + 1);
    createDirectory(full_path.substr(0, current_position));
  }
}

LoggerRepository &LoggerRepository::getInstance() {
  try {
    static LoggerRepository instance(LOGFILE_NAME, 1024 * 1024 * 100, 25);
    return instance;
  } catch (exception const &e) {
    cerr << "Could not instantiate logger repository due to runtime exception: "
         << endl
         << e.what() << endl;
    cerr << "Falling back to null logger!" << endl
         << "WARNING! All logs will be lost!" << endl;

    static LoggerRepository instance;
    return instance;
  }
}

shared_ptr<Logger> LoggerRepository::registerLoger(const string &logger_name) {

  return file_sink_ ? make_shared<Logger>(file_sink_, logger_name) : nullptr;
}

LoggerRepository::LoggerRepository(const std::string &logfile_name,
                                   size_t max_logfile_size,
                                   size_t max_logfile_count) {

  try {
    createDirectoryTree(formatPath(LOG_DIR_PATH));
    string filepath =
        formatPath(LOG_DIR_PATH) + string(DIR_SPECIFIER) + logfile_name;

    file_sink_ = make_shared<sinks::rotating_file_sink_mt>(
        filepath, max_logfile_size, max_logfile_count, true);
    configure();
  } catch (exception const &e) {
    throw runtime_error(e.what());
  }
}

LoggerRepository::LoggerRepository() {
  file_sink_ = make_shared<sinks::null_sink_st>();
}

LoggerRepository::~LoggerRepository() { shutdown(); }

void LoggerRepository::configure(const std::string &logging_pattern,
                                 SeverityLevel level) {
  file_sink_->set_pattern(logging_pattern);
  file_sink_->set_level(getSPDLogLevel(level));
}

shared_ptr<sinks::sink> LoggerRepository::file_sink_ = nullptr;