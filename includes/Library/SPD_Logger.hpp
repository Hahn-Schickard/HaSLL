/**
 * @file SPD_Logger.hpp
 * @author Dovydas Girdvainis (dovydas.girdvainis@hahn-schickard.de)
 * @version 0.1
 * @date 2022-09-01
 *
 * @copyright Copyright (c) 2022
 *
 */

#ifndef __LOGGER_HPP
#define __LOGGER_HPP

#include "SPD_SeverityLevel.hpp"
#include "spdlog/spdlog.h"

#ifdef ASYNC_LOGGING
#include "spdlog/async.h"
#endif

#include <memory>
#include <string>
#include <vector>

namespace HaSLL {

/**
 * @brief Logging wrapper
 *
 */
struct SPD_Logger : Logger {
  using SinkPtr = std::shared_ptr<spdlog::sinks::sink>;

  /**
   * @brief Construct a new Logger object
   * @attention This ctor should only be called by @ref
   * LoggerRepository
   *
   * @param sinks
   * @param logger_name
   */
  SPD_Logger(const std::string& logger_name,
      Deregistrator deregistrator,
      std::vector<SinkPtr> sinks);

  ~SPD_Logger();

  /**
   * @brief Configures the logging level for this instance
   *
   * @param level
   */
  void configure(SeverityLevel level = SeverityLevel::DEBUG) override;

  /**
   * @brief Logs a message to SeverityLevel.
   * Example use:
   * @code
   * logger->log(SeverityLevel::TRACE, "Welcome to a frontend for spdlog!");
   *
   * @param level
   * @param message
   */
  void log(SeverityLevel level, const std::string& message) override;

  /**
   * @brief Immediatlly prints out all of the messages to a given sink, in async
   * mode this will post a message requsting a flush
   *
   */
  void flush() override;

  /**
   * @brief Adds a new sink to this logger
   *
   * @param sink
   */
  void addSink(const SinkPtr& sink);

  /**
   * @brief Removes a sink from this logger
   *
   * @param sink
   */
  void removeSink(const SinkPtr& sink);

private:
  std::shared_ptr<spdlog::logger> logger_;
};

using SPD_LoggerPtr = std::shared_ptr<SPD_Logger>;
} // namespace HaSLL
/** @} */
#endif //__LOGGER_HPP