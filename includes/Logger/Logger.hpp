/**
 * @file Logger.hpp
 * @author Dovydas Girdvainis (dovydas.girdvainis@hahn-schickard.de)
 * @version 0.1
 * @date 2019-11-07
 *
 * @copyright Copyright (c) 2019
 *
 */
#ifndef __LOGGER_HPP
#define __LOGGER_HPP

#include "spdlog/common.h"
#include "spdlog/spdlog.h"

#ifdef ASYNC_LOGGING
#include "spdlog/async.h"
#endif

#include <memory>
#include <string>
#include <vector>

/**
 * @addtogroup HaSLL
 * @brief Logging Frontend
 *
 */
namespace HaSLL {
  /**
 * @enum SeverityLevelEnum
 * @brief Seretiy logging levels in hierarchical order.
 *
 * Heighest order takes presidence. For example, if logging level is set to
 * INFO, DEBUG and TRACE messages will not be show, whereas INFO, WARNNING,
 * ERROR and CRITICAL will be.
 *
 */
  typedef enum SeverityLevelEnum {
    TRACE,    /*!< Severity level 0 */
    DEBUG,    /*!< Severity level 1 */
    INFO,     /*!< Severity level 2 */
    WARNNING, /*!< Severity level 3 */
    ERROR,    /*!< Severity level 4 */
    CRITICAL, /*!< Severity level 5 */
  } SeverityLevel;

  ///@cond
  inline spdlog::level::level_enum getSPDLogLevel(SeverityLevel level) {
    switch(level) {
      case SeverityLevel::CRITICAL:
	return spdlog::level::critical;
      case SeverityLevel::DEBUG:
	return spdlog::level::debug;
      case SeverityLevel::ERROR:
	return spdlog::level::err;
      case SeverityLevel::INFO:
	return spdlog::level::info;
      case SeverityLevel::TRACE:
	return spdlog::level::trace;
      case SeverityLevel::WARNNING:
	return spdlog::level::warn;
      default:
	return spdlog::level::off;
    }
  }
  ///@endcond

  /**
 * @brief Logging wrapper
 *
 */
  class Logger {
   public:
    /**
   * @brief Construct a new Logger object
   * @attention This ctor should only be called by @ref
   * LoggerRepository
   *
   * @param sinks
   * @param logger_name
   */
    Logger(std::vector<std::shared_ptr<spdlog::sinks::sink>> sinks,
        const std::string& logger_name);
    /**
   * @brief Configures the logging level for this instance
   *
   * @param level
   */
    void configure(SeverityLevel level = SeverityLevel::DEBUG);

    /**
   * @brief Logs a message to SeverityLevel.
   * Example use:
   * @code
   * logger->log(SeverityLevel::TRACE, "Welcome to a frontend for spdlog!");
   *
   * @param level
   * @param message
   */
    void log(SeverityLevel level, spdlog::string_view_t message);

    /**
   * @brief Logs a message to SeverityLevel with variadic arguments.
   * Example use:
   * @code
   * logger->log(SeverityLevel::ERROR, "Some error message with arg: {}", 1);
   * logger->log(SeverityLevel::WARNNING, "Easy padding in numbers like {:08d}",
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
    template<typename... Args>
    void log(SeverityLevel level,
        spdlog::string_view_t message,
        const Args&... args) {
#ifdef USE_SOURCE_FILE_NFO
      SPDLOG_LOGGER_CALL(logger_, getSPDLogLevel(level), args...);
#else
      logger_->log(getSPDLogLevel(level), message, args...);
#endif
    }

   private:
    std::shared_ptr<spdlog::logger> logger_;
  };
}   // namespace HaSLL
/** @} */
#endif   //__LOGGER_HPP