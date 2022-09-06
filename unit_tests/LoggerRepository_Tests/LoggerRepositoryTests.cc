#include "LoggerManager.hpp"
#include "SPD_LoggerRepository.hpp"
#include "SPD_SinkInterface.hpp"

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

// NOLINTBEGIN

struct MockSink {
  MOCK_METHOD(void, sinkOutput, (SeverityLevel, string));
  MOCK_METHOD(void, flushStream, ());
};

// NOLINTNEXTLINE
TEST(LoggerRepositoryTests, canRegisterLogger) {
  // set global severity level to warning so info messages are not logged
  LoggerManager::configure(SeverityLevel::WARNING);
  auto logger = LoggerManager::registerLogger("Test Logger 1");

  EXPECT_NE(logger, nullptr);
  EXPECT_EQ(logger->getName(), "Test Logger 1");
}

// NOLINTNEXTLINE
TEST(LoggerRepositoryTests, canChangePattern) {
  auto logger = LoggerManager::registerLogger("Logger That Can Log");
  LoggerManager::configure("%v");
  logger->log(SeverityLevel::CRITICAL, "Hello world!");
#ifdef ASYNC_LOGGING
  // sleep for atleast twice the standard flush period to make sure msg is
  // flushed
  this_thread::sleep_for(2s);
#endif
  auto logfile_loc = filesystem::current_path().append("testing/test.log");
  EXPECT_TRUE(filesystem::exists(logfile_loc));
  ifstream logfile(logfile_loc.string());
  string logged_msg;
  getline(logfile, logged_msg);
  logfile.close();
  EXPECT_EQ(logged_msg, "Hello world!");
}

// NOLINTNEXTLINE
TEST(LoggerRepositoryTests, canDeregisterLogger) {
  auto logger = LoggerManager::registerLogger("Test Logger 2");

  EXPECT_NE(logger, nullptr);
  EXPECT_EQ(logger->getName(), "Test Logger 2");

  EXPECT_NO_THROW(LoggerManager::deregisterLogger(logger->getName()));
  EXPECT_THROW(LoggerManager::getLogger("Test Logger 2"), out_of_range);
}

struct ClassWithLogging {
  ClassWithLogging() : logger(LoggerManager::registerTypedLogger(this)) {}
  ~ClassWithLogging() { logger->deregister(); }

public:
  LoggerPtr logger;
};

// NOLINTNEXTLINE
TEST(LoggerRepositoryTests, canRegisterAndDeregisterTypedLogger) {
  auto* loggable_class = new ClassWithLogging();

  EXPECT_NE(loggable_class->logger, nullptr);
  EXPECT_EQ(loggable_class->logger->getName(), "ClassWithLogging");

  delete loggable_class;
  EXPECT_THROW(LoggerManager::getLogger("ClassWithLogging"), out_of_range);
}

// NOLINTNEXTLINE
TEST(LoggerRepositoryTests, canRegisterAndDeregisterSink) {
  MockSink mock_sink;
  shared_ptr<spdlog::sinks::sink> custom_sink;
  string formatting_pattern = "[%H:%M:%S:%e] %v";
#ifdef ASYNC_LOGGING
  custom_sink = make_shared<SPD_SinkInterface_mt>(formatting_pattern,
      bind(&MockSink::sinkOutput,
          &mock_sink,
          placeholders::_1,
          placeholders::_2),
      bind(&MockSink::flushStream, &mock_sink));
#else
  custom_sink = make_shared<SPD_SinkInterface>(formatting_pattern,
      bind(&MockSink::sinkOutput,
          &mock_sink,
          placeholders::_1,
          placeholders::_2),
      bind(&MockSink::flushStream, &mock_sink));
#endif
  auto logger_repo =
      static_pointer_cast<SPD_LoggerRepository>(LoggerManager::getRepo());
  logger_repo->registerSink(custom_sink);

  EXPECT_CALL(mock_sink, sinkOutput(::testing::_, ::testing::_)).Times(1);
  auto logger = LoggerManager::registerLogger("Test Logger");
  logger->log(SeverityLevel::CRITICAL, "Scary log info");
#ifdef ASYNC_LOGGING
  EXPECT_CALL(mock_sink, flushStream()).Times(::testing::AtLeast(1));
  logger->flush();
  // sleep for atleast twice the standard flush period to make sure msg is
  // flushed
  this_thread::sleep_for(2s);
#endif
  logger_repo->deregisterSink(custom_sink);
  logger->log(SeverityLevel::CRITICAL, "More scary log info");
}
// NOLINTEND
