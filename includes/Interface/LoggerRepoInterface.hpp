/**
 * @file LoggerRepoInterface.hpp
 * @author Dovydas Girdvainis (dovydas.girdvainis@hahn-schickard.de)
 * @version 0.1
 * @date 2022-09-01
 *
 * @copyright Copyright (c) 2022
 *
 */

#ifndef __LOGGER_REPOSITORY_INTERFACE_HPP
#define __LOGGER_REPOSITORY_INTERFACE_HPP

#include "Logger.hpp"

#include <memory>
#include <unordered_map>

namespace HaSLI {

struct LoggerRepoInterface {
  using LoggerMap = std::unordered_map<std::string, LoggerPtr>;

  virtual ~LoggerRepoInterface() = default;

  virtual LoggerPtr registerLogger(const std::string&, Logger::Deregistrator);

  virtual void deregisterLogger(const std::string&);

  virtual LoggerPtr getLogger(const std::string&);

  virtual LoggerMap getLoggers();

  virtual void configurePattern(const std::string&);

  virtual void configureLevel(SeverityLevel);
};

using LoggerRepoPtr = std::shared_ptr<LoggerRepoInterface>;
} // namespace HaSLI

#endif //__LOGGER_REPOSITORY_INTERFACE_HPP