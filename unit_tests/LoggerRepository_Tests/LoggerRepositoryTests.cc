#include "LoggerRepository.hpp"
#include "SinkInterface.hpp"

#include <filesystem>
#include <fstream>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <iostream>

#ifdef ASYNC_LOGGING
#include <thread>
#endif

using namespace std;
using namespace HaSLL;

struct MockSink {
  MOCK_METHOD1(sinkOutput, void(string msg));
  MOCK_METHOD0(flushStream, void());
};

class LoggerRepositoryTests_Fixture : public ::testing::Test {

protected:
  void SetUp() override {
    string test_config =
        filesystem::current_path().append("testConfig.json").string();
    LoggerRepository::initialise(test_config);
    LoggerRepository &repository = LoggerRepository::getInstance();
  }
};

TEST(LoggerRepositoryTests, throwsInvalidArgumentOnBadAccess) {
  EXPECT_THROW(LoggerRepository::getInstance(), invalid_argument);
}

TEST_F(LoggerRepositoryTests_Fixture, canBuildInstanceFromConfig) {
  string test_config =
      filesystem::current_path().append("testConfig.json").string();
  LoggerRepository::initialise(test_config);
  LoggerRepository::getInstance();

  EXPECT_TRUE(filesystem::exists(filesystem::current_path().append("testing")));
  EXPECT_TRUE(filesystem::exists(
      filesystem::current_path().append("testing/test.log")));
}
TEST_F(LoggerRepositoryTests_Fixture, canRegisterLogger) {
  auto logger = LoggerRepository::getInstance().registerLoger("Test Logger 1");

  EXPECT_NE(logger, nullptr);
  EXPECT_EQ(logger->getName(), "Test Logger 1");
}

TEST_F(LoggerRepositoryTests_Fixture, canChangePattern) {
  LoggerRepository::getInstance().configurePattern("%v");
  auto logger =
      LoggerRepository::getInstance().registerLoger("Logger That Can Log");
  logger->log(SeverityLevel::CRITICAL, "Hello world!");
  logger->flushMessages();
#ifdef ASYNC_LOGGING
  // sleep for atleast twice the standard fulsh period to make sure msg is
  // flushed
  this_thread::sleep_for(2s);
#endif
  EXPECT_TRUE(filesystem::exists(
      filesystem::current_path().append("testing/test.log")));
  ifstream logfile(
      filesystem::current_path().append("testing/test.log").string());
  string logged_msg;
  getline(logfile, logged_msg);
  logfile.close();
  EXPECT_EQ(logged_msg, "Hello world!");
}

TEST_F(LoggerRepositoryTests_Fixture, canDeregisterLogger) {
  auto logger = LoggerRepository::getInstance().registerLoger("Test Logger 2");

  EXPECT_NE(logger, nullptr);
  EXPECT_EQ(logger->getName(), "Test Logger 2");

  LoggerRepository::getInstance().deregisterLoger(logger->getName());
  logger = LoggerRepository::getInstance().getLogger("Test Logger 2");
  EXPECT_EQ(logger, nullptr);
}

struct ClassWithLogging {
  shared_ptr<Logger> logger;

  ClassWithLogging()
      : logger(LoggerRepository::getInstance().registerTypedLoger(this)) {}

  ~ClassWithLogging() {
    LoggerRepository::getInstance().deregisterLoger(logger->getName());
  }
};

TEST_F(LoggerRepositoryTests_Fixture, canRegisterAndDeregisterTypedLogger) {
  ClassWithLogging *loggable_class = new ClassWithLogging();

  EXPECT_NE(loggable_class->logger, nullptr);
  EXPECT_EQ(loggable_class->logger->getName(), "ClassWithLogging");

  delete loggable_class;
  auto logger = LoggerRepository::getInstance().getLogger("ClassWithLogging");
  EXPECT_EQ(logger, nullptr);
}

TEST_F(LoggerRepositoryTests_Fixture, canRegisterAndDeregisterSink) {
  MockSink mock_sink;
  shared_ptr<spdlog::sinks::sink> custom_sink;
  string formatting_pattern = "[%H:%M:%S:%e] %v";
#ifdef ASYNC_LOGGING
  custom_sink = make_shared<SinkInterface_mt>(
      formatting_pattern,
      bind(&MockSink::sinkOutput, &mock_sink, placeholders::_1),
      bind(&MockSink::flushStream, &mock_sink));
#else
  custom_sink = make_shared<SinkInterface_st>(
      formatting_pattern,
      bind(&MockSink::sinkOutput, &mock_sink, placeholders::_1),
      bind(&MockSink::flushStream, &mock_sink));
#endif
  LoggerRepository::registerSink(custom_sink);

  EXPECT_CALL(mock_sink, sinkOutput(::testing::_)).Times(1);
  EXPECT_CALL(mock_sink, flushStream()).Times(::testing::AtLeast(1));
  auto logger = LoggerRepository::getInstance().registerLoger("Test Logger");
  logger->log(SeverityLevel::CRITICAL, "Scary log info");
#ifdef ASYNC_LOGGING
  logger->flushMessages();
  // sleep for atleast twice the standard fulsh period to make sure msg is
  // flushed
  this_thread::sleep_for(2s);
#endif
  LoggerRepository::deregisterSink(custom_sink);
  logger->log(SeverityLevel::CRITICAL, "More scary log info");
}
