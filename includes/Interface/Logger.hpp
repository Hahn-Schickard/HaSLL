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
 * Info, Debug and Trace messages will not be show, whereas Info, Warning,
 * Error and Critical will be.
 *
 */
enum class SeverityLevel {
  Trace, /*!< Severity level 0 */
  Debug, /*!< Severity level 1 */
  Info, /*!< Severity level 2 */
  Warning, /*!< Severity level 3 */
  Error, /*!< Severity level 4 */
  Critical, /*!< Severity level 5 */
  Off /*!< Disables logging */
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
   * logger->log(SeverityLevel::Trace, "Welcome to a frontend for spdlog!");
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
   * logger->log(SeverityLevel::Error, "Some error message with arg: {}", 1);
   * logger->log(SeverityLevel::Warning, "Easy padding in numbers like {:08d}",
   *             12);
   * logger->log(SeverityLevel::Critical,
   *             "Support for int: {0:d};  hex: {0:x};  oct: {0:o}; bin: {0:b}",
   *             42);
   * logger->log(SeverityLevel::Info, "Support for floats {:03.2f}", 1.23456);
   * logger->log(SeverityLevel::Info, "Positional args are {1} {0}..", "too",
   *             "supported");
   * logger->log(SeverityLevel::Debug, "{:<30}", "left aligned");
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
   * @brief Decorated call to log(SeverityLevel::Critical, message). Logs the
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
   * @brief Decorated call to log(SeverityLevel::Error, message). Logs the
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
   * @brief Decorated call to log(SeverityLevel::Warning, message). Logs the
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
   * @brief Decorated call to log(SeverityLevel::Info, message). Logs the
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
   * @brief Decorated call to log(SeverityLevel::Debug, message). Logs the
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
   * @brief Decorated call to log(SeverityLevel::Trace, message). Logs the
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
   * @brief Decorated call to log(SeverityLevel::Critical, message, ...args).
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
    log(SeverityLevel::Critical, message, args...);
  }

  /**
   * @brief Decorated call to log(SeverityLevel::Error, message, ...args).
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
    log(SeverityLevel::Error, message, args...);
  }

  /**
   * @brief Decorated call to log(SeverityLevel::Warning, message, ...args).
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
    log(SeverityLevel::Warning, message, args...);
  }

  /**
   * @brief Decorated call to log(SeverityLevel::Info, message, ...args).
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
    log(SeverityLevel::Info, message, args...);
  }

  /**
   * @brief Decorated call to log(SeverityLevel::Debug, message, ...args).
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
    log(SeverityLevel::Debug, message, args...);
  }

  /**
   * @brief Decorated call to log(SeverityLevel::Trace, message, ...args).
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
    log(SeverityLevel::Trace, message, args...);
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