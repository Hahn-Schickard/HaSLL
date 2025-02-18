/**
 * @file SPD_Logger.hpp
 * @author Dovydas Girdvainis (dovydas.girdvainis@hahn-schickard.de)
 * @version 0.1
 * @date 2022-09-01
 *
 * @copyright Copyright (c) 2022
 *
 */

#ifndef __HASLL_SPD_LOGGER_HPP
#define __HASLL_SPD_LOGGER_HPP

#include "Logger.hpp"
#include "SPD_SeverityLevel.hpp"
#include "spdlog/spdlog.h"

#ifdef ASYNC_LOGGING
#include "Threadsafe_Containers/SharedPtr.hpp"
#include "spdlog/async.h"
#include <shared_mutex>
#endif

#include <memory>
#include <string>
#include <unordered_map>

namespace HaSLL {

/**
 * @brief SPD based Logger implementation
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
      const Deregistrator& deregistrator,
      const std::unordered_map<size_t, SinkPtr>& sinks_map);

  ~SPD_Logger() override;

  /**
   * @brief Logger::setLevel(SeverityLevel) implementation
   *
   * @param level
   */
  void setLevel(SeverityLevel level = SeverityLevel::Debug) override;

  /**
   * @brief Logger::log(SeverityLevel, const std::string&) implementation
   *
   * @param level
   * @param message
   */
  void log(SeverityLevel level, const std::string& message) const override;

  /**
   * @brief Logger::flush() implementation. Immediately prints out all of the
   * messages to a given sink, in async mode this will post a message requesting
   * a flush
   *
   */
  void flush() const override;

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
#ifdef ASYNC_LOGGING
  using ReadLock = std::shared_lock<std::shared_mutex>;
  using WriteLock = std::unique_lock<std::shared_mutex>;

  mutable std::shared_mutex mx_;
#endif
  std::weak_ptr<spdlog::logger> logger_;
};

#ifdef ASYNC_LOGGING
using SPD_LoggerPtr = Threadsafe::MutexSharedPtr<SPD_Logger>;
#else
using SPD_LoggerPtr = std::shared_ptr<SPD_Logger>;
#endif
} // namespace HaSLL

#endif //__HASLL_SPD_LOGGER_HPP