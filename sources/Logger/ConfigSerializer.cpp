#include "ConfigSerializer.hpp"

#include "Utility.hpp"

#include <exception>
#include <fstream>
#include <nlohmann/json.hpp>
#include <string>

using namespace std;
using namespace HaSLL;
using json = nlohmann::json;

namespace nlohmann {

  NLOHMANN_JSON_SERIALIZE_ENUM(SeverityLevelEnum,
      {{TRACE, "trace"},
          {DEBUG, "debug"},
          {INFO, "info"},
          {WARNNING, "warnning"},
          {ERROR, "error"},
          {CRITICAL, "critical"}})

  void to_json(json& j, const LoggerConfig& config) {
    j = json {{"logfile_path", config.getLogfilePath()},
        {"logfile_name", config.getLogfileName()},
        {"message_pattern", config.getLoggignPattern()},
        {"logging_level", config.getLoggingLevel()},
        {"log_to_standard_output", config.logToSTD()},
        {"maximum_file_count", config.getFileCount()},
        {"maximum_file_size_MB", config.getFileSize()}};
  }

  void from_json(const json& j, LoggerConfig& config) {
    string logfile_path    = j.at("logfile_path").get<string>();
    string logfile_name    = j.at("logfile_name").get<string>();
    string logging_pattern = j.at("message_pattern").get<string>();
    SeverityLevel logging_level
        = j.at("logging_level").get<SeverityLevelEnum>();
    bool log_to_std   = j.at("log_to_standard_output").get<bool>();
    size_t file_count = j.at("maximum_file_count").get<size_t>();
    size_t file_size  = j.at("maximum_file_size_MB").get<size_t>();
    config            = LoggerConfig(logfile_path,
        logfile_name,
        logging_pattern,
        logging_level,
        log_to_std,
        file_count,
        file_size);
  }

}   // namespace nlohmann

LoggerConfig HaSLL::deserializeConfig(const string& file_path) {
  ifstream input_file_stream(file_path);
  if(input_file_stream) {
    nlohmann::json j;
    input_file_stream >> j;
    return j.get<LoggerConfig>();
  } else {
    return LoggerConfig();
  }
}

bool HaSLL::serializeConfig(const string& file_path,
    const LoggerConfig& config) {
  ofstream output_file_stream(file_path);
  if(output_file_stream) {
    nlohmann::json j = config;

    output_file_stream << j << endl;
    return true;
  } else {
    return false;
  }
}