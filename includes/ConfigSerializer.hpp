#ifndef __LOGGER_CONFIG_JSON_SERIALIZER_
#define __LOGGER_CONFIG_JSON_SERIALIZER_

#include "Configuration.hpp"

#include <string>

namespace HaSLL {
/**
 * @brief Deserialize a JSON file into Configuration
 *
 * @param file_path
 * @return Configuration
 */
Configuration deserializeConfig(const std::string& file_path);
} // namespace HaSLL

#endif //__LOGGER_CONFIG_JSON_SERIALIZER_