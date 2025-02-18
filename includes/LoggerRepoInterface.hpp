/**
 * @file LoggerRepoInterface.hpp
 * @author Dovydas Girdvainis (dovydas.girdvainis@hahn-schickard.de)
 * @version 0.1
 * @date 2022-09-01
 *
 * @copyright Copyright (c) 2022
 *
 */

#ifndef __HASLL_LOGGER_REPOSITORY_INTERFACE_HPP
#define __HASLL_LOGGER_REPOSITORY_INTERFACE_HPP

#include "Logger.hpp"
#include "SinkInterface.hpp"

#ifdef ASYNC_LOGGING
#include "Threadsafe_Containers/SharedPtr.hpp"
#endif

#include <memory>
#include <unordered_map>

namespace HaSLL {

/**
 * @brief %Logger Repository Interface definition for custom logging mechanism
 * implementations. Used by LoggerManager::initialise()
 *
 */
struct LoggerRepoInterface {
#ifdef ASYNC_LOGGING
  using LoggerWeakPtr = Threadsafe::MutexWeakPtr<Logger>;
#else
  using LoggerWeakPtr = std::weak_ptr<Logger>;
#endif
  using LoggerMap = std::unordered_map<std::string, LoggerWeakPtr>;

  virtual ~LoggerRepoInterface() = default;

  /**
   * @brief Create a new logger with a given name. This method SHOULD ONLY be
   * used by LoggerManager::registerLogger(const std::string&)
   *
   * If the requested Logger already exists, returns that instance
   *
   * @throws std::runtime_error if base implementation is called
   *
   * @return LoggerPtr
   */
  virtual LoggerPtr registerLogger(
      const std::string&, const Logger::Deregistrator&);

  /**
   * @brief Remove a logger with a given name from the global registry
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::out_of_range if no logger with the given name is found
   *
   */
  virtual void deregisterLogger(const std::string&);

  /**
   * @brief Adds a given sink to the repository
   *
   * @throws std::runtime_error if base implementation is called
   *
   * @return size_t - sink id
   */
  virtual size_t addSink(SinkInterfacePtr&&);

  /**
   * @brief Removes a sink from the repository
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::out_of_range if no logger with the given name is found
   *
   */
  virtual void removeSink(size_t);

  /**
   * @brief Look for a Logger with a given name and return it if found.
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::out_of_range if no logger with the given name is found
   * @throws std::logic_error if internally managed weak_ptr has expired
   *
   * @return LoggerPtr
   */
  virtual LoggerPtr getLogger(const std::string&);

  /**
   * @brief Get all of the managed loggers
   *
   * @throws std::runtime_error if base implementation is called
   *
   * @return LoggerMap
   */
  virtual LoggerMap getLoggers();

  /**
   * @brief Configure the logged message format
   *
   * @throws std::runtime_error if base implementation is called
   *
   */
  virtual void configure(const std::string&);

  /**
   * @brief Configure the global logging level
   *
   * @throws std::runtime_error if base implementation is called
   *
   */
  virtual void configure(SeverityLevel);

  /**
   * @brief Configure both global logging level and log message format at the
   * same time
   *
   * @param level
   * @param format
   */
  void configure(SeverityLevel level, const std::string& format);
};

using LoggerRepoPtr = std::unique_ptr<LoggerRepoInterface>;

LoggerRepoPtr makeDefaultRepository();
LoggerRepoPtr makeDefaultRepository(const std::string& config_filepath);
} // namespace HaSLL

#endif //__HASLL_LOGGER_REPOSITORY_INTERFACE_HPP