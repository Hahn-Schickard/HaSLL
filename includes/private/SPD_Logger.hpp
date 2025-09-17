#ifndef __HASLL_SPD_LOGGER_HPP
#define __HASLL_SPD_LOGGER_HPP

#include "Logger.hpp"
#include "SPD_SeverityLevel.hpp"
#include "SPD_Sink.hpp"

#include <spdlog/spdlog.h>

#ifdef ASYNC_LOGGING
#include <shared_mutex>
#include <spdlog/async.h>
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
      const std::unordered_map<size_t, SPD_SinkPtr>& sinks_map);

  ~SPD_Logger() override;

  /**
   * @brief Logger::setLevel(SeverityLevel) implementation
   *
   * @param level
   */
  void setLevel(SeverityLevel level) override;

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
  void addSink(const SPD_SinkPtr& sink);

  /**
   * @brief Removes a sink from this logger
   *
   * @param sink
   */
  void removeSink(const SPD_SinkPtr& sink);

private:
#ifdef ASYNC_LOGGING
  using ReadLock = std::shared_lock<std::shared_mutex>;
  using WriteLock = std::unique_lock<std::shared_mutex>;

  mutable std::shared_mutex mx_;
#endif
  std::weak_ptr<spdlog::logger> logger_;
};

using SPD_LoggerPtr = std::shared_ptr<SPD_Logger>;
} // namespace HaSLL

#endif //__HASLL_SPD_LOGGER_HPP