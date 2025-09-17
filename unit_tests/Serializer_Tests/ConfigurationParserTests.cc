#include "SPD_ConfigSerializer.hpp"

#include <filesystem>
#include <gtest/gtest.h>

extern std::filesystem::path execute_dir;

namespace HaSLL::testing {
using namespace std;
using namespace std::filesystem;

TEST(ConfigParserTests, throwsAnExceptionOnNonExistantConfig) {
  EXPECT_THROW(deserializeConfig("nonExistant.json"), system_error);
}

TEST(ConfigParserTests, throwsAnExceptionOnBadSetting) {
  auto test_config =
      execute_dir / path("bad_log_to_standard_output_setting.json");
  EXPECT_THROW(deserializeConfig(test_config.string()), exception);
  test_config = execute_dir / path("bad_logfile_name_setting.json");
  EXPECT_THROW(deserializeConfig(test_config.string()), exception);
  test_config = execute_dir / path("bad_logfile_path_setting.json");
  EXPECT_THROW(deserializeConfig(test_config.string()), exception);
  test_config = execute_dir / path("bad_logging_level_setting.json");
  EXPECT_THROW(deserializeConfig(test_config.string()), exception);
  test_config = execute_dir / path("bad_item_queue_size_setting.json");
  EXPECT_THROW(deserializeConfig(test_config.string()), exception);
  test_config = execute_dir / path("bad_thread_count_setting.json");
  EXPECT_THROW(deserializeConfig(test_config.string()), exception);
  test_config = execute_dir / path("bad_maximum_file_count_setting.json");
  EXPECT_THROW(deserializeConfig(test_config.string()), exception);
  test_config = execute_dir / path("bad_maximum_file_size_MB_setting.json");
  EXPECT_THROW(deserializeConfig(test_config.string()), exception);
  test_config = execute_dir / path("bad_flush_period_setting.json");
  EXPECT_THROW(deserializeConfig(test_config.string()), exception);
  test_config = execute_dir / path("bad_message_pattern_setting.json");
  EXPECT_THROW(deserializeConfig(test_config.string()), exception);
}

TEST(ConfigParserTests, fallsBackToTraceLevelOnTypo) {
  auto test_config = execute_dir / path("typo_in_logging_level_setting.json");
  auto config = deserializeConfig(test_config.string());

  EXPECT_EQ(config.getLoggingLevel(), SeverityLevel::Trace);
}

TEST(ConfigParserTests, canDeserializeConfig) {
  auto test_config = execute_dir / path("passing1.json");
  auto config = deserializeConfig(test_config.string());

  EXPECT_EQ(config.getLogfilePath(), "./passing");
  EXPECT_EQ(config.getLogfileName(), "passing1.log");
  EXPECT_EQ(config.getLoggingPattern(), "%v");
  EXPECT_EQ(config.getLoggingLevel(), SeverityLevel::Error);
  EXPECT_EQ(config.logToSTD(), true);
  EXPECT_EQ(config.getQueueSize(), 8192);
  EXPECT_EQ(config.getThreadCount(), 2);
  EXPECT_EQ(config.getFileCount(), 30);
  EXPECT_EQ(config.getFileSize(), 209715200);
  EXPECT_EQ(config.getFlushPeriod(), 1);
}
} // namespace HaSLL::testing