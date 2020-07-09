#include "ConfigSerializer.hpp"

#include <gtest/gtest.h>

using namespace std;
using namespace HaSLL;

TEST(ConfigParserTests, canDeserializeConfig) {
  LoggerConfig config = deserializeConfig("passing1.json");

  EXPECT_EQ(config.getLogfilePath(), "./passing");
  EXPECT_EQ(config.getLogfileName(), "passing1.log");
  EXPECT_EQ(config.getLoggingPattern(), "%v");
  EXPECT_EQ(config.getLoggingLevel(), SeverityLevel::ERROR);
  EXPECT_EQ(config.logToSTD(), true);
  EXPECT_EQ(config.getQueueSize(), 8192);
  EXPECT_EQ(config.getThreadCount(), 2);
  EXPECT_EQ(config.getFileCount(), 30);
  EXPECT_EQ(config.getFileSize(), 209715200);
  EXPECT_EQ(config.getFlushPeriod(), 1);
}

TEST(ConfigParserTests, fallsBackToDefaultsOnFail) {
  LoggerConfig config = deserializeConfig("nonExistant.json");

  EXPECT_EQ(config.getLogfilePath(), "./log");
  EXPECT_EQ(config.getLogfileName(), "logfile.log");
  EXPECT_EQ(config.getLoggingPattern(),
            "[%Y-%m-%d-%H:%M:%S:%F %z][%n]%^[%l]: %v%$");
  EXPECT_EQ(config.getLoggingLevel(), SeverityLevel::DEBUG);
  EXPECT_EQ(config.logToSTD(), false);
  EXPECT_EQ(config.getQueueSize(), 1192);
  EXPECT_EQ(config.getThreadCount(), 1);
  EXPECT_EQ(config.getFileCount(), 25);
  EXPECT_EQ(config.getFileSize(), 104857600);
  EXPECT_EQ(config.getFlushPeriod(), -1);
}

TEST(ConfigParserTests, throwsAnExceptionOnBadSetting) {
  EXPECT_THROW(deserializeConfig("bad_log_to_standard_output_setting.json"),
               exception);
  EXPECT_THROW(deserializeConfig("bad_logfile_name_setting.json"), exception);
  EXPECT_THROW(deserializeConfig("bad_logfile_path_setting.json"), exception);
  EXPECT_THROW(deserializeConfig("bad_logging_level_setting.json"), exception);
  EXPECT_THROW(deserializeConfig("bad_item_queue_size_setting.json"),
               exception);
  EXPECT_THROW(deserializeConfig("bad_thread_count_setting.json"), exception);
  EXPECT_THROW(deserializeConfig("bad_maximum_file_count_setting.json"),
               exception);
  EXPECT_THROW(deserializeConfig("bad_maximum_file_size_MB_setting.json"),
               exception);
  EXPECT_THROW(deserializeConfig("bad_flush_period_setting.json"), exception);
  EXPECT_THROW(deserializeConfig("bad_message_pattern_setting.json"),
               exception);
}

TEST(ConfigParserTests, fallsBackToTraceLevelOnTypo) {
  LoggerConfig config = deserializeConfig("typo_in_logging_level_setting.json");

  EXPECT_EQ(config.getLoggingLevel(), SeverityLevel::TRACE);
}