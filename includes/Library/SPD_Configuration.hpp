/**
 * @file SPD_Configuration.hpp
 * @author Dovydas Girdvainis (dovydas.girdvainis@hahn-schickard.de)
 * @version 0.1
 * @date 2022-09-01
 *
 * @copyright Copyright (c) 2022
 *
 */

#ifndef __HASLL_LOGGER_REPOSITORY_SPD_CONFIGURATION_HPP
#define __HASLL_LOGGER_REPOSITORY_SPD_CONFIGURATION_HPP

#include "SPD_SeverityLevel.hpp"

#include <cstdint>
#include <string>


namespace HaSLL {
/**
 * @brief SPD Logger Repo %Configuration Container
 *
 */
struct SPD_Configuration {
  /**
   * @brief Default SPD Logger Repo %Configuration
   *
   */
  SPD_Configuration();

  /**
   * @brief Simple SPD Logger Repo %Configuration
   *
   * @param logfile_path
   * @param logfile_name
   * @param logging_pattern
   * @param logging_level
   * @param log_to_std
   */
  SPD_Configuration(std::string logfile_path,
      std::string logfile_name,
      std::string logging_pattern,
      SeverityLevel logging_level,
      bool log_to_std);

  /**
   * @brief Fully qualified SPD Logger Repo %Configuration
   *
   * @param logfile_path
   * @param logfile_name
   * @param logging_pattern
   * @param logging_level
   * @param log_to_std
   * @param file_count
   * @param file_size_in_MB
   */
  SPD_Configuration(std::string logfile_path,
      std::string logfile_name,
      std::string logging_pattern,
      SeverityLevel logging_level,
      bool log_to_std,
      size_t queue_size,
      size_t thread_count,
      size_t file_count,
      size_t file_size_in_MB,
      uint16_t flush_period);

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
   * @brief Returns the amount of messages will be saved in a backlog queue.
   * Used only for async logging
   *
   * @return size_t
   */
  size_t getQueueSize() const;

  /**
   * @brief Returns the amount of backup threads. Used only for async
   logging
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

private:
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
};
} // namespace HaSLL

#endif //__HASLL_LOGGER_REPOSITORY_SPD_CONFIGURATION_HPP