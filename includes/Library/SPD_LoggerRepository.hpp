/**
 * @file SPD_LoggerRepository.hpp
 * @author Dovydas Girdvainis (dovydas.girdvainis@hahn-schickard.de)
 * @version 0.1
 * @date 2022-09-01
 *
 * @copyright Copyright (c) 2022
 *
 */

#ifndef __SPD_LOGGER_REPOSITORY_HPP
#define __SPD_LOGGER_REPOSITORY_HPP

#include "LoggerRepoInterface.hpp"
#include "SPD_Configuration.hpp"
#include "SPD_Logger.hpp"
#include "SPD_SeverityLevel.hpp"

#ifdef ASYNC_LOGGING
#include "Threadsafe_Containers/SharedPtr.hpp"
#endif

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#ifdef DOXYGEN
/**
 * @brief Enables asynchronous logging.
 *
 * Defaults to OFF
 *
 * Defined at compile time with -DASYNC_LOGGING or
 * add_compile_definitions(ASYNC_LOGGING) from CMakeLists.txt
 *
 */
#define ASYNC_LOGGING
#endif

namespace HaSLL {
/**
 * @brief SPD based implementation of LoggerRepoInterface, used by
 * LoggerManager::initialise() method
 *
 */
struct SPD_LoggerRepository : LoggerRepoInterface {
#ifdef ASYNC_LOGGING
  using SPD_LoggerWeakPtr = Threadsafe::MutexWeakPtr<SPD_Logger>;
#else
  using SPD_LoggerWeakPtr = std::weak_ptr<SPD_Logger>;
#endif
  using LoggerMap = LoggerRepoInterface::LoggerMap;

  /**
   * @brief Initializes the repository with default configuration:
   *
   * Logfile location = ".";
   * Logfile name = "logfile";
   * Logging pattern = "";
   * Logging Level = SeverityLevel::TRACE;
   * Log to console = false;
   * Queue size = 1192;
   * Thread count = 1;
   * Max File Count = 25;
   * Max File size (in MB) = 100;
   * Flush period = -1;
   */
  SPD_LoggerRepository();

  /**
   * @brief Initialises the repository with a given configuration
   *
   * @param configuration
   * @return SPD_LoggerRepository&
   */
  SPD_LoggerRepository(const SPD_Configuration& config);

  /**
   * @brief Tries to deserialize a file from a given filepath and initialize the
   * repository with the configuration defined in it
   *
   * @return SPD_LoggerRepository&
   */
  SPD_LoggerRepository(const std::string& filepath);

  /**
   * @brief Destroy the SPD_Logger Repository object and clean up the SPD_Logger
   * registry
   *
   */
  ~SPD_LoggerRepository() = default;

  /**
   * @brief Adds a new sink to the repository for all loggers to use.
   *
   * @param sink
   */
  void registerSink(const SPD_Logger::SinkPtr& sink);

  /**
   * @brief Removes a sink from the repository
   *
   * @param sink
   */
  void deregisterSink(const SPD_Logger::SinkPtr& sink);

  /* LoggerRepositoryInterface method implementation definitions */

  LoggerPtr registerLogger(const std::string& logger_name,
      Logger::Deregistrator deregistrator) override;

  void deregisterLogger(const std::string& logger_name) override;

  LoggerPtr getLogger(const std::string& logger_name) override;

  LoggerMap getLoggers() override;

  void configure(const std::string& logging_pattern) override;

  void configure(SeverityLevel level) override;

private:
  SPD_LoggerPtr makeLogger(
      const std::string& name, Logger::Deregistrator deregistrator);

  std::vector<SPD_Logger::SinkPtr> sinks_;
  std::unordered_map<std::string, SPD_LoggerWeakPtr> loggers_;
  SeverityLevel global_level_;
  std::string previous_pattern_;
};

using SPD_LoggerRepositoryPtr = std::shared_ptr<SPD_LoggerRepository>;
} // namespace HaSLL

#endif //__SPD_LOGGER_REPOSITORY_HPP