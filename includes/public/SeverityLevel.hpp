#ifndef __HASLL_LOGGER_SEVERITY_LEVEL_HPP
#define __HASLL_LOGGER_SEVERITY_LEVEL_HPP

#include "HaSLL_Export.hpp"
#include <string>

namespace HaSLL {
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

HASLL_EXPORT std::string toString(SeverityLevel level);
} // namespace HaSLL

#endif // __HASLL_LOGGER_SEVERITY_LEVEL_HPP