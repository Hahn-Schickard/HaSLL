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

  void from_json(const json& j, LoggerConfig& config) {
    string logfile_name    = j.at("logfile_name").get<string>();
    string logging_pattern = j.at("message_pattern").get<string>();
    SeverityLevel logging_level
        = j.at("logging_level").get<SeverityLevelEnum>();
    config = LoggerConfig(logfile_name, logging_pattern, logging_level);
  }

}   // namespace nlohmann

LoggerConfig deserializeConfig(const string& file_path) {
  ifstream input_file_stream(file_path);
  if(input_file_stream) {
    nlohmann::json j;
    input_file_stream >> j;
    return j.get<LoggerConfig>();
  } else {
    return LoggerConfig("./log/logfile.log",
        "[%Y-%m-%d-%H:%M:%S:%F %z][%n]%^[%l]: %v%$",
        SeverityLevel::INFO);
  }
}