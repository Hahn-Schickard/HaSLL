#ifndef __LOGGER_CONFIG_JSON_SERIALIZER_
#define __LOGGER_CONFIG_JSON_SERIALIZER_

#include "Utility.hpp"

#include <string>

namespace HaSLL {

  class LoggerConfig {
   public:
    LoggerConfig()
        : LoggerConfig("./log",
              "logfile.log",
              "[%Y-%m-%d-%H:%M:%S:%F %z][%n]%^[%l]: %v%$",
              SeverityLevel::INFO,
              false,
              25,
              100) {}

    LoggerConfig(const std::string& logfile_path,
        const std::string& logfile_name,
        const std::string& logging_pattern,
        SeverityLevel logging_level,
        bool log_to_std,
        size_t file_count,
        size_t file_size_in_MB)
        : logfile_path_(logfile_path)
        , logfile_name_(logfile_name)
        , message_pattern_(logging_pattern)
        , logging_level_(logging_level)
        , log_to_std_(log_to_std)
        , file_count_(file_count)
        , file_size_(1024 * 1024 * file_size_in_MB) {}

    std::string getLogfilePath() const {
      return logfile_path_;
    }

    std::string getLogfileName() const {
      return logfile_name_;
    }

    std::string getLoggignPattern() const {
      return message_pattern_;
    }

    SeverityLevel getLoggingLevel() const {
      return logging_level_;
    }

    bool logToSTD() const {
      return log_to_std_;
    }

    size_t getFileCount() const {
      return file_count_;
    }

    size_t getFileSize() const {
      return file_size_;
    }

   private:
    std::string logfile_path_;
    std::string logfile_name_;
    std::string message_pattern_;
    SeverityLevel logging_level_;
    bool log_to_std_;
    size_t file_count_;
    size_t file_size_;
  };

  LoggerConfig deserializeConfig(const std::string& file_path);
  bool serializeConfig(const std::string& file_path,
      const LoggerConfig& config);
}   // namespace HaSLL

#endif   //__LOGGER_CONFIG_JSON_SERIALIZER_