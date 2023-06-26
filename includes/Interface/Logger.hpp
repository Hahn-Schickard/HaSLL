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

#ifdef ASYNC_LOGGING
#include "Threadsafe_Containers/SharedPtr.hpp"
#endif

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

/**
 * @brief A named logging class interface that allows the user to log various
 * messages in a generic way
 *
 */
struct Logger {
  typedef void (*Deregistrator)(const std::string&);

  Logger(const std::string& name, Deregistrator deregistrator);
  virtual ~Logger();

  /**
   * @brief Returns the name of this logger
   *
   * @return std::string
   */
  std::string getName() const;

  /**
   * @brief Removes this logger from the global logger registry
   *
   */
  void deregister();

  /**
   * @brief Configures the logging level for this instance
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::nested_exception if base implementation encounters an
   * exception
   *
   * @param level
   */
  virtual void configure(SeverityLevel);

  /**
   * @brief Logs a message to SeverityLevel.
   * Example use:
   * @code
   * logger->log(SeverityLevel::TRACE, "Welcome to a frontend for spdlog!");
   * @endcode
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::nested_exception if base implementation encounters an
   * exception
   *
   * @param level
   * @param message
   */
  virtual void log(SeverityLevel, const std::string&) const;

  /**
   * @brief Immediately prints out all of the messages to a given sink, in async
   * mode this will post a message requesting a flush
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::nested_exception if base implementation encounters an
   * exception
   *
   */
  virtual void flush() const;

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
   * @throws std::runtime_error if base implementation is called
   * @throws std::nested_exception if base implementation encounters an
   * exception
   *
   * @tparam Args
   * @param level
   * @param message
   * @param args
   */
  template <typename... Args>
  void log(
      SeverityLevel level, const std::string& base, const Args&... args) const {
    auto message = fmt::format(base, args...);
    log(level, message);
  }

  /**
   * @brief Decorated call to log(SeverityLevel::CRITICAL, message). Logs the
   * given message as a critical message.
   *
   * @see log(SeverityLevel, const std::string&)
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::nested_exception if base implementation encounters an
   * exception
   *
   * @param message
   */
  void critical(const std::string& message) const;

  /**
   * @brief Decorated call to log(SeverityLevel::ERROR, message). Logs the
   * given message as an error message.
   *
   * @see log(SeverityLevel, const std::string&)
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::nested_exception if base implementation encounters an
   * exception
   *
   * @param message
   */
  void error(const std::string& message) const;

  /**
   * @brief Decorated call to log(SeverityLevel::WARNING, message). Logs the
   * given message as a warning message.
   *
   * @see log(SeverityLevel, const std::string&)
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::nested_exception if base implementation encounters an
   * exception
   *
   * @param message
   */
  void warning(const std::string& message) const;

  /**
   * @brief Decorated call to log(SeverityLevel::INFO, message). Logs the
   * given message as an informational message.
   *
   * @see log(SeverityLevel, const std::string&)
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::nested_exception if base implementation encounters an
   * exception
   *
   * @param message
   */
  void info(const std::string& message) const;

  /**
   * @brief Decorated call to log(SeverityLevel::DEBUG, message). Logs the
   * given message as a debug message.
   *
   * @see log(SeverityLevel, const std::string&)
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::nested_exception if base implementation encounters an
   * exception
   *
   * @param message
   */
  void debug(const std::string& message) const;

  /**
   * @brief Decorated call to log(SeverityLevel::TRACE, message). Logs the
   * given message as a trace message.
   *
   * @see log(SeverityLevel, const std::string&)
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::nested_exception if base implementation encounters an
   * exception
   *
   * @param message
   */
  void trace(const std::string& message) const;

  /**
   * @brief Decorated call to log(SeverityLevel::CRITICAL, message, ...args).
   * Formats the given message with the given arguments and logs it as a
   * critical message
   *
   * @see log(SeverityLevel, const std::string&, Args...)
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::nested_exception if base implementation encounters an
   * exception
   *
   * @tparam Args
   * @param message
   * @param args
   */
  template <typename... Args>
  void critical(const std::string& message, const Args&... args) const {
    log(SeverityLevel::CRITICAL, message, args...);
  }

  /**
   * @brief Decorated call to log(SeverityLevel::ERROR, message, ...args).
   * Formats the given message with the given arguments and logs it as an
   * error message
   *
   * @see log(SeverityLevel, const std::string&, Args...)
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::nested_exception if base implementation encounters an
   * exception
   *
   * @tparam Args
   * @param message
   * @param args
   */
  template <typename... Args>
  void error(const std::string& message, const Args&... args) const {
    log(SeverityLevel::ERROR, message, args...);
  }

  /**
   * @brief Decorated call to log(SeverityLevel::WARNING, message, ...args).
   * Formats the given message with the given arguments and logs it as a
   * warning message
   *
   * @see log(SeverityLevel, const std::string&, Args...)
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::nested_exception if base implementation encounters an
   * exception
   *
   * @tparam Args
   * @param message
   * @param args
   */
  template <typename... Args>
  void warning(const std::string& message, const Args&... args) const {
    log(SeverityLevel::WARNING, message, args...);
  }

  /**
   * @brief Decorated call to log(SeverityLevel::INFO, message, ...args).
   * Formats the given message with the given arguments and logs it as an
   * informational message
   *
   * @see log(SeverityLevel, const std::string&, Args...)
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::nested_exception if base implementation encounters an
   * exception
   *
   * @tparam Args
   * @param message
   * @param args
   */
  template <typename... Args>
  void info(const std::string& message, const Args&... args) const {
    log(SeverityLevel::INFO, message, args...);
  }

  /**
   * @brief Decorated call to log(SeverityLevel::DEBUG, message, ...args).
   * Formats the given message with the given arguments and logs it as a
   * debug message
   *
   * @see log(SeverityLevel, const std::string&, Args...)
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::nested_exception if base implementation encounters an
   * exception
   *
   * @tparam Args
   * @param message
   * @param args
   */
  template <typename... Args>
  void debug(const std::string& message, const Args&... args) const {
    log(SeverityLevel::DEBUG, message, args...);
  }

  /**
   * @brief Decorated call to log(SeverityLevel::TRACE, message, ...args).
   * Formats the given message with the given arguments and logs it as a
   * trace message
   *
   * @see log(SeverityLevel, const std::string&, Args...)
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::nested_exception if base implementation encounters an
   * exception
   *
   * @tparam Args
   * @param message
   * @param args
   */
  template <typename... Args>
  void trace(const std::string& message, const Args&... args) const {
    log(SeverityLevel::TRACE, message, args...);
  }

private:
  std::string name_;
  Deregistrator deregistrate_;
};

#ifdef ASYNC_LOGGING
using LoggerPtr = Threadsafe::MutexSharedPtr<Logger>;
#else
using LoggerPtr = std::shared_ptr<Logger>;
#endif
} // namespace HaSLI

#endif //__LOGGER_INTERFACE_HPP