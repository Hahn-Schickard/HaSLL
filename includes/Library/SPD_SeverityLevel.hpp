/**
 * @file SPD_SeverityLevel.hpp
 * @author Dovydas Girdvainis (dovydas.girdvainis@hahn-schickard.de)
 * @version 0.1
 * @date 2022-09-01
 *
 * @copyright Copyright (c) 2022
 *
 */

#ifndef __SPD_LOGGER_UTILITY_FUNCTIONS_
#define __SPD_LOGGER_UTILITY_FUNCTIONS_

#include "Logger.hpp"
#include "spdlog/common.h"

namespace HaSLL {
using namespace HaSLI;

/**
 * @brief converts the generic SeverityLevel into spdlog specific enum value
 *
 * @param level
 * @return spdlog::level::level_enum
 */
inline spdlog::level::level_enum getLoggingLevel(SeverityLevel level) {
  switch (level) {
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
  case SeverityLevel::WARNING:
    return spdlog::level::warn;
  case SeverityLevel::OFF:
  default:
    return spdlog::level::off;
  }
}

/**
 * @brief Converts SPD Logging level enum value into more generic SeverityLevel
 *
 * @param level
 * @return SeverityLevel
 */
inline SeverityLevel getSeverityLevel(spdlog::level::level_enum level) {
  switch (level) {
  case spdlog::level::critical:
    return SeverityLevel::CRITICAL;
  case spdlog::level::debug:
    return SeverityLevel::DEBUG;
  case spdlog::level::err:
    return SeverityLevel::ERROR;
  case spdlog::level::info:
    return SeverityLevel::INFO;
  case spdlog::level::trace:
    return SeverityLevel::TRACE;
  case spdlog::level::warn:
    return SeverityLevel::WARNING;
  case spdlog::level::off:
  default:
    return SeverityLevel::OFF;
  }
}

} // namespace HaSLL

#endif //__SPD_LOGGER_UTILITY_FUNCTIONS_