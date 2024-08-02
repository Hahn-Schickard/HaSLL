/**
 * @file SPD_ConfigSerializer.hpp
 * @author Dovydas Girdvainis (dovydas.girdvainis@hahn-schickard.de)
 * @version 0.1
 * @date 2022-09-01
 *
 * @copyright Copyright (c) 2022
 *
 */

#ifndef __HASLL_SPD_CONFIG_JSON_SERIALIZER_HPP
#define __HASLL_SPD_CONFIG_JSON_SERIALIZER_HPP

#include "SPD_Configuration.hpp"

#include <string>

namespace HaSLL {
/**
 * @brief Deserialize a JSON file into Configuration
 *
 * @param file_path
 * @return SPD_Configuration
 */
SPD_Configuration deserializeConfig(const std::string& file_path);
} // namespace HaSLL

#endif //__HASLL_SPD_CONFIG_JSON_SERIALIZER_HPP