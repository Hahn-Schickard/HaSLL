#ifndef __HASLL_LOGGER_REPOSITORY_CONFIGURATION_HPP
#define __HASLL_LOGGER_REPOSITORY_CONFIGURATION_HPP

#include "SeverityLevel.hpp"

#include <string>

namespace HaSLL {
/**
 * @brief Logger Configuration Container
 *
 */
class Configuration {
  std::string logfile_path_;
  std::string logfile_name_;
  std::string message_pattern_;
  SeverityLevel logging_level_;
  bool log_to_std_;
  size_t queue_size_;
  size_t thread_count_;
  size_t file_count_;
  size_t file_size_;
  int64_t flush_period_;

public:
  Configuration();
  /**
   * @brief Construct a new Logger Config object
   *
   * @param logfile_path
   * @param logfile_name
   * @param logging_pattern
   * @param logging_level
   * @param log_to_std
   * @param file_count
   * @param file_size_in_MB
   */
  Configuration(const std::string &logfile_path,
                const std::string &logfile_name,
                const std::string &logging_pattern, SeverityLevel logging_level,
                bool log_to_std, size_t queue_size, size_t thread_count,
                size_t file_count, size_t file_size_in_MB,
                int64_t flush_period);
  /**
   * @brief Get the path to the logging life
   *
   * @return std::string
   */
  std::string getLogfilePath() const;
  /**
   * @brief Get the Logfile Name
   *
   * @return std::string
   */
  std::string getLogfileName() const;

  /**
   * @brief Get the Logging Message Pattern
   *
   * @return std::string
   */
  std::string getLoggingPattern() const;

  /**
   * @brief Get the Logging Level
   *
   * @return SeverityLevel
   */
  SeverityLevel getLoggingLevel() const;

  /**
   * @brief check if standard output is required
   *
   * @return true
   * @return false
   */
  bool logToSTD() const;

  /**
   * @brief Returns the ammount of messages will be saved in a bavklog queue.
   * Used only for async logging
   *
   * @return size_t
   */
  size_t getQueueSize() const;

  /**
   * @brief Returns the ammount of backup threads. Used only for async logging
   *
   * @return size_t
   */
  size_t getThreadCount() const;

  /**
   * @brief Get the Maximum Logging File Count
   *
   * @return size_t
   */
  size_t getFileCount() const;

  /**
   * @brief Get the Maximum Logging File Size
   *
   * @return size_t
   */
  size_t getFileSize() const;

  int64_t getFlushPeriod() const;
};
} // namespace HaSLL

#endif //__HASLL_LOGGER_REPOSITORY_CONFIGURATION_HPP