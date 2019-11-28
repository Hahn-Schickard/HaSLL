#ifndef __LOGGER_CONFIG_JSON_SERIALIZER_
#define __LOGGER_CONFIG_JSON_SERIALIZER_

#include "Utility.hpp"

#include <string>

namespace HaSLL {

  class LoggerConfig {
   public:
    LoggerConfig(const std::string& logfile_name,
        const std::string& logging_pattern,
        SeverityLevel logging_level)
        : logfile_name_(logfile_name)
        , message_pattern_(logging_pattern)
        , logging_level_(logging_level) {}

    std::string getLogfileName() {
      return logfile_name_;
    }

    std::string getLoggignPattern() {
      return message_pattern_;
    }

    SeverityLevel getLoggingLevel() {
      return logging_level_;
    }

   private:
    std::string logfile_name_;
    std::string message_pattern_;
    SeverityLevel logging_level_;
  };
}   // namespace HaSLL

#endif   //__LOGGER_CONFIG_JSON_SERIALIZER_