#include "Configuration.hpp"

using namespace std;

namespace HaSLL {

Configuration::Configuration()
    : Configuration(string(), string(), string(), SeverityLevel::TRACE, false,
          1192, 1, 25, 100, -1) {}

Configuration::Configuration(const std::string& logfile_path,
    const std::string& logfile_name, const std::string& logging_pattern,
    SeverityLevel logging_level, bool log_to_std, size_t queue_size,
    size_t thread_count, size_t file_count, size_t file_size_in_MB,
    int64_t flush_period)
    : logfile_path_(logfile_path), logfile_name_(logfile_name),
      message_pattern_(logging_pattern), logging_level_(logging_level),
      log_to_std_(log_to_std), queue_size_(queue_size),
      thread_count_(thread_count), file_count_(file_count),
      file_size_(1024 * 1024 * file_size_in_MB), flush_period_(flush_period) {}

std::string Configuration::getLogfilePath() const { return logfile_path_; }

std::string Configuration::getLogfileName() const { return logfile_name_; }

std::string Configuration::getLoggingPattern() const {
  return message_pattern_;
}

SeverityLevel Configuration::getLoggingLevel() const { return logging_level_; }

bool Configuration::logToSTD() const { return log_to_std_; }

size_t Configuration::getQueueSize() const { return queue_size_; }

size_t Configuration::getThreadCount() const { return thread_count_; }

size_t Configuration::getFileCount() const { return file_count_; }

size_t Configuration::getFileSize() const { return file_size_; }

int64_t Configuration::getFlushPeriod() const { return flush_period_; }
} // namespace HaSLL
