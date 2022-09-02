/**
 * @file LoggerManager.hpp
 * @author Dovydas Girdvainis (dovydas.girdvainis@hahn-schickard.de)
 * @version 0.1
 * @date 2022-09-01
 *
 * @copyright Copyright (c) 2022
 *
 */

#ifndef __LOGGER_MANAGER_HPP
#define __LOGGER_MANAGER_HPP

#include "LoggerRepoInterface.hpp"

#include <memory>
#include <unordered_map>

namespace HaSLI {

struct LoggerManager {
  using LoggerMap = LoggerRepoInterface::LoggerMap;

  /**
   * @brief Initialises the LoggerManager with a given repo implementation
   *
   * @attention This method MUST be called before any other method is used.
   *
   * @param repo
   */
  static void initialise(LoggerRepoPtr repo);

  /**
   * @brief Destroys the internal logger repository
   *
   */
  static void terminate();

  ///@cond
  LoggerManager(LoggerManager const&) = delete;
  LoggerManager(LoggerManager&&) = delete;
  LoggerManager& operator=(LoggerManager const&) = delete;
  LoggerManager& operator=(LoggerManager&&) = delete;
  ///@endcond

  /**
   * @brief Registers a new logger with a given name to the logger repository
   *
   * @throws std::runtime_error if base implementation is called
   *
   * @return LoggerPtr
   */
  static LoggerPtr registerLogger(const std::string&);

  /**
   * @brief Registers a new logger to the logger repository by using it's type
   * as a name
   *
   * @throws std::runtime_error if base implementation is called
   *
   * @tparam T
   * @return LoggerPtr
   */
  template <typename T> static LoggerPtr registerTypedLogger(T name) {
    return registerLogger(getTypeName(name));
  }

  /**
   * @brief Tries to remove a logger by a given name.
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::out_of_range if given logger name was not found
   */
  static void deregisterLogger(const std::string&);

  /**
   * @brief Tries to find a logger with a given name.
   *
   * @throws std::out_of_range if given logger name was not found
   *
   * @return LoggerPtr
   */
  static LoggerPtr getLogger(const std::string&);

  static LoggerMap getLoggers();

  /**
   * @brief Changes the global logging pattern
   *
   * This method is thread save, if @ref ASYNC_LOGGING is activated.
   *
   * @param logging_pattern
   */
  static void configurePattern(const std::string& logging_pattern);

  /**
   * @brief Changes the global logging pattern for all managed loggers
   *
   * @param level
   */
  static void configureLevel(SeverityLevel level);

  static LoggerRepoPtr getRepo();

private:
  LoggerManager();
  ~LoggerManager();

  template <typename T> static std::string getTypeName(const T& type) {
    return demangle(typeid(type));
  }

  static std::string demangle(const std::type_info& type);

  static LoggerRepoPtr repo_;
};
} // namespace HaSLI

#endif //__LOGGER_MANAGER_HPP