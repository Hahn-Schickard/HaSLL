#include "../../sources/Library/SPD_ConfigSerializer.hpp"

#include <filesystem>
#include <gtest/gtest.h>

using namespace std;
using namespace HaSLL;

// NOLINTBEGIN

// NOLINTNEXTLINE
TEST(ConfigParserTests, throwsAnExceptionOnNonExistantConfig) {
  EXPECT_THROW(deserializeConfig("nonExistant.json"), system_error);
}

// NOLINTNEXTLINE
TEST(ConfigParserTests, throwsAnExceptionOnBadSetting) {
  string test_config = filesystem::current_path()
                           .append("bad_log_to_standard_output_setting.json")
                           .string();
  EXPECT_THROW(deserializeConfig(test_config), exception);
  test_config = filesystem::current_path()
                    .append("bad_logfile_name_setting.json")
                    .string();
  EXPECT_THROW(deserializeConfig(test_config), exception);
  test_config = filesystem::current_path()
                    .append("bad_logfile_path_setting.json")
                    .string();
  EXPECT_THROW(deserializeConfig(test_config), exception);
  test_config = filesystem::current_path()
                    .append("bad_logging_level_setting.json")
                    .string();
  EXPECT_THROW(deserializeConfig(test_config), exception);
  test_config = filesystem::current_path()
                    .append("bad_item_queue_size_setting.json")
                    .string();
  EXPECT_THROW(deserializeConfig(test_config), exception);
  test_config = filesystem::current_path()
                    .append("bad_thread_count_setting.json")
                    .string();
  EXPECT_THROW(deserializeConfig(test_config), exception);
  test_config = filesystem::current_path()
                    .append("bad_maximum_file_count_setting.json")
                    .string();
  EXPECT_THROW(deserializeConfig(test_config), exception);
  test_config = filesystem::current_path()
                    .append("bad_maximum_file_size_MB_setting.json")
                    .string();
  EXPECT_THROW(deserializeConfig(test_config), exception);
  test_config = filesystem::current_path()
                    .append("bad_flush_period_setting.json")
                    .string();
  EXPECT_THROW(deserializeConfig(test_config), exception);
  test_config = filesystem::current_path()
                    .append("bad_message_pattern_setting.json")
                    .string();
  EXPECT_THROW(deserializeConfig(test_config), exception);
}

// NOLINTNEXTLINE
TEST(ConfigParserTests, fallsBackToTraceLevelOnTypo) {
  string test_config = filesystem::current_path()
                           .append("typo_in_logging_level_setting.json")
                           .string();
  auto config = deserializeConfig(test_config);

  EXPECT_EQ(config.getLoggingLevel(), SeverityLevel::Trace);
}

// NOLINTNEXTLINE
TEST(ConfigParserTests, canDeserializeConfig) {
  string test_config =
      filesystem::current_path().append("passing1.json").string();
  auto config = deserializeConfig(test_config);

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
// NOLINTEND
