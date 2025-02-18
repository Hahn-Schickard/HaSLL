#include "SPD_ConfigSerializer.hpp"

#include <fstream>
#include <nlohmann/json.hpp>
#include <string>
#include <system_error>

using namespace std;
using namespace HaSLL;
using json = nlohmann::json;

namespace nlohmann {

// clang-format off
// NOLINTNEXTLINE
NLOHMANN_JSON_SERIALIZE_ENUM(SeverityLevel, 
  {
    {SeverityLevel::Trace, "trace"}, 
    {SeverityLevel::Debug, "debug"},
    {SeverityLevel::Info, "info"}, 
    {SeverityLevel::Warning, "warning"},
    {SeverityLevel::Error, "error"}, 
    {SeverityLevel::Critical, "critical"}
  }
)
// clang-format on

// NOLINTNEXTLINE(readability-identifier-naming)
void from_json(const json& j, SPD_Configuration& config) {
  string logfile_path = j.at("logfile_path").get<string>();
  string logfile_name = j.at("logfile_name").get<string>();
  string logging_pattern = j.at("message_pattern").get<string>();
  SeverityLevel logging_level = j.at("logging_level").get<SeverityLevel>();
  bool log_to_std = j.at("log_to_standard_output").get<bool>();
  size_t queue_size = j.at("item_queue_size").get<size_t>();
  size_t thread_count = j.at("thread_count").get<size_t>();
  size_t file_count = j.at("maximum_file_count").get<size_t>();
  size_t file_size = j.at("maximum_file_size_MB").get<size_t>();
  int64_t flush_period = j.at("flush_period").get<int64_t>();
  config = SPD_Configuration(logfile_path,
      logfile_name,
      logging_pattern,
      logging_level,
      log_to_std,
      queue_size,
      thread_count,
      file_count,
      file_size,
      static_cast<uint16_t>(flush_period));
}

} // namespace nlohmann

SPD_Configuration HaSLL::deserializeConfig(const string& file_path) {
  ifstream input_file_stream(file_path);
  if (input_file_stream) {
    nlohmann::json j;
    input_file_stream >> j;
    return j.get<SPD_Configuration>();
  } else {
    throw system_error(make_error_code(errc::no_such_file_or_directory));
  }
}