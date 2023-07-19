#include "SPD_Configuration.hpp"

#include <algorithm>

using namespace std;
using namespace HaSLI;

namespace HaSLL {

static constexpr auto DEFAULT_LOGFILE_LOC = ".";
static constexpr auto DEFAULT_LOGFILE_NAME = "logfile.log";
static constexpr auto DEFAULT_LOGGING_PATTERN = "";
static constexpr auto DEFAULT_LOGGING_LEVEL = SeverityLevel::TRACE;
static constexpr auto DEFAULT_LOG_TO_CONSOLE = true;
static constexpr auto DEFAULT_QUEUE_SIZE = 1192;
static constexpr auto DEFAULT_THREAD_COUNT = 1;
static constexpr auto DEFAULT_MAX_FILE_COUNT = 25;
static constexpr auto DEFAULT_MAX_FILE_SIZE = 100;
static constexpr auto DEFAULT_FLUSH_PERIOD = -1;

SPD_Configuration::SPD_Configuration()
    : SPD_Configuration(DEFAULT_LOGFILE_LOC,
          DEFAULT_LOGFILE_NAME,
          DEFAULT_LOGGING_PATTERN,
          DEFAULT_LOGGING_LEVEL,
          DEFAULT_LOG_TO_CONSOLE,
          DEFAULT_QUEUE_SIZE,
          DEFAULT_THREAD_COUNT,
          DEFAULT_MAX_FILE_COUNT,
          DEFAULT_MAX_FILE_SIZE,
          DEFAULT_FLUSH_PERIOD) {}

SPD_Configuration::SPD_Configuration(string logfile_path,
    string logfile_name,
    string logging_pattern,
    SeverityLevel logging_level,
    bool log_to_std)
    : SPD_Configuration(move(logfile_path),
          move(logfile_name),
          move(logging_pattern),
          logging_level,
          log_to_std,
          DEFAULT_QUEUE_SIZE,
          DEFAULT_THREAD_COUNT,
          DEFAULT_MAX_FILE_COUNT,
          DEFAULT_MAX_FILE_SIZE,
          DEFAULT_FLUSH_PERIOD) {}

static constexpr auto MEGABYTE_MULTIPLIER = 1048576;

SPD_Configuration::SPD_Configuration(string logfile_path,
    string logfile_name,
    string logging_pattern,
    SeverityLevel logging_level,
    bool log_to_std,
    size_t queue_size, // NOLINT(bugprone-easily-swappable-parameters)
    size_t thread_count,
    size_t file_count,
    size_t file_size_in_mb,
    int64_t flush_period)
    : logfile_path_(move(logfile_path)), logfile_name_(move(logfile_name)),
      message_pattern_(move(logging_pattern)), logging_level_(logging_level),
      log_to_std_(log_to_std), queue_size_(queue_size),
      thread_count_(thread_count), file_count_(file_count),
      file_size_(MEGABYTE_MULTIPLIER * file_size_in_mb),
      flush_period_(flush_period) {}

string SPD_Configuration::getLogfilePath() const { return logfile_path_; }

string SPD_Configuration::getLogfileName() const { return logfile_name_; }

string SPD_Configuration::getLoggingPattern() const { return message_pattern_; }

SeverityLevel SPD_Configuration::getLoggingLevel() const {
  return logging_level_;
}

bool SPD_Configuration::logToSTD() const { return log_to_std_; }

size_t SPD_Configuration::getQueueSize() const { return queue_size_; }

size_t SPD_Configuration::getThreadCount() const { return thread_count_; }

size_t SPD_Configuration::getFileCount() const { return file_count_; }

size_t SPD_Configuration::getFileSize() const { return file_size_; }

int64_t SPD_Configuration::getFlushPeriod() const { return flush_period_; }
} // namespace HaSLL
