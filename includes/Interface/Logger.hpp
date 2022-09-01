/**
 * @file Logger.hpp
 * @author Dovydas Girdvainis (dovydas.girdvainis@hahn-schickard.de)
 * @version 0.1
 * @date 2022-08-29
 *
 * @copyright Copyright (c) 2022
 *
 */

#ifndef __LOGGER_INTERFACE_HPP
#define __LOGGER_INTERFACE_HPP

#include <fmt/core.h>

#include <functional>
#include <memory>
#include <string>
#include <typeinfo>

namespace HaSLI {
/**
 * @enum SeverityLevelEnum
 * @brief Severity logging levels in hierarchical order.
 *
 * Highest order takes president. For example, if logging level is set to
 * INFO, DEBUG and TRACE messages will not be show, whereas INFO, WARNING,
 * ERROR and CRITICAL will be.
 *
 */
enum class SeverityLevel {
  TRACE, /*!< Severity level 0 */
  DEBUG, /*!< Severity level 1 */
  INFO, /*!< Severity level 2 */
  WARNING, /*!< Severity level 3 */
  ERROR, /*!< Severity level 4 */
  CRITICAL, /*!< Severity level 5 */
  OFF /*!< Disables logging */
};

std::string toString(SeverityLevel level);

struct Logger {
  using Deregistrator = std::function<void(std::string)>;

  Logger(std::string name, Deregistrator deregistrator);
  ~Logger();

  /**
   * @brief Returns the name of this logger
   *
   * @return std::string
   */
  std::string getName();

  void deregister();

  /**
   * @brief Configures the logging level for this instance
   *
   * @throws std::runtime_error if base implementation is called
   *
   * @param level
   */
  virtual void configure(SeverityLevel);

  /**
   * @brief Logs a message to SeverityLevel.
   * Example use:
   * @code
   * logger->log(SeverityLevel::TRACE, "Welcome to a frontend for spdlog!");
   *
   * @throws std::runtime_error if base implementation is called
   *
   * @param level
   * @param message
   */
  virtual void log(SeverityLevel, const std::string&);

  /**
   * @brief Immediately prints out all of the messages to a given sink, in async
   * mode this will post a message requesting a flush
   *
   * @throws std::runtime_error if base implementation is called
   *
   */
  virtual void flush();

  /**
   * @brief Logs a message to SeverityLevel with variadic arguments.
   * Example use:
   * @code
   * logger->log(SeverityLevel::ERROR, "Some error message with arg: {}", 1);
   * logger->log(SeverityLevel::WARNING, "Easy padding in numbers like {:08d}",
   *             12);
   * logger->log(SeverityLevel::CRITICAL,
   *             "Support for int: {0:d};  hex: {0:x};  oct: {0:o}; bin: {0:b}",
   *             42);
   * logger->log(SeverityLevel::INFO, "Support for floats {:03.2f}", 1.23456);
   * logger->log(SeverityLevel::INFO, "Positional args are {1} {0}..", "too",
   *             "supported");
   * logger->log(SeverityLevel::DEBUG, "{:<30}", "left aligned");
   * @endcode
   *
   * @tparam Args
   * @param level
   * @param message
   * @param args
   */
  template <typename... Args>
  void log(SeverityLevel level, const std::string& base, const Args&... args) {
    auto message = fmt::format(base, args...);
    log(level, message);
  }

  void critical(const std::string& message);

  void error(const std::string& message);

  void warning(const std::string& message);

  void info(const std::string& message);

  void debug(const std::string& message);

  void trace(const std::string& message);

  template <typename... Args>
  void critical(const std::string& message, const Args&... args) {
    log(SeverityLevel::CRITICAL, message, args...);
  }

  template <typename... Args>
  void error(const std::string& message, const Args&... args) {
    log(SeverityLevel::ERROR, message, args...);
  }

  template <typename... Args>
  void warning(const std::string& message, const Args&... args) {
    log(SeverityLevel::WARNING, message, args...);
  }

  template <typename... Args>
  void info(const std::string& message, const Args&... args) {
    log(SeverityLevel::INFO, message, args...);
  }

  template <typename... Args>
  void debug(const std::string& message, const Args&... args) {
    log(SeverityLevel::DEBUG, message, args...);
  }

  template <typename... Args>
  void trace(const std::string& message, const Args&... args) {
    log(SeverityLevel::TRACE, message, args...);
  }

private:
  std::string name_;
  Deregistrator deregistrate_;
};
using LoggerPtr = std::shared_ptr<Logger>;
} // namespace HaSLI

#endif //__LOGGER_INTERFACE_HPP