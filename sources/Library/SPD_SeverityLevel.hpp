/**
 * @file SPD_SeverityLevel.hpp
 * @author Dovydas Girdvainis (dovydas.girdvainis@hahn-schickard.de)
 * @version 0.1
 * @date 2022-09-01
 *
 * @copyright Copyright (c) 2022
 *
 */

#ifndef __HASLL_SPD_LOGGER_UTILITY_FUNCTIONS_
#define __HASLL_SPD_LOGGER_UTILITY_FUNCTIONS_

#include "SeverityLevel.hpp"
#include "spdlog/common.h"

namespace HaSLL {

/**
 * @brief converts the generic SeverityLevel into spdlog specific enum value
 *
 * @param level
 * @return spdlog::level::level_enum
 */
inline spdlog::level::level_enum getLoggingLevel(SeverityLevel level) {
  switch (level) {
  case SeverityLevel::Critical:
    return spdlog::level::critical;
  case SeverityLevel::Debug:
    return spdlog::level::debug;
  case SeverityLevel::Error:
    return spdlog::level::err;
  case SeverityLevel::Info:
    return spdlog::level::info;
  case SeverityLevel::Trace:
    return spdlog::level::trace;
  case SeverityLevel::Warning:
    return spdlog::level::warn;
  case SeverityLevel::Off:
    [[fallthrough]];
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
    return SeverityLevel::Critical;
  case spdlog::level::debug:
    return SeverityLevel::Debug;
  case spdlog::level::err:
    return SeverityLevel::Error;
  case spdlog::level::info:
    return SeverityLevel::Info;
  case spdlog::level::trace:
    return SeverityLevel::Trace;
  case spdlog::level::warn:
    return SeverityLevel::Warning;
  case spdlog::level::off:
  default:
    return SeverityLevel::Off;
  }
}

} // namespace HaSLL

#endif //__HASLL_SPD_LOGGER_UTILITY_FUNCTIONS_