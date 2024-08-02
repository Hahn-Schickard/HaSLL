#include "LoggerManager.hpp"

#include <filesystem>
#include <fstream>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <iostream>
#include <thread>

using namespace std;
using namespace HaSLL;

// NOLINTBEGIN

struct MockSink : public SinkInterface {
  MockSink(const string& pattern) : SinkInterface(pattern) {}

  MOCK_METHOD(void, sink_it, (const string&, SeverityLevel), (override));
  MOCK_METHOD(void, flush_it, (), (override));
};

// NOLINTNEXTLINE
TEST(LoggerRepositoryTests, canRegisterLogger) {
  // set global severity level to warning so info messages are not logged
  LoggerManager::configure(SeverityLevel::Warning);
  auto logger = LoggerManager::registerLogger("Test Logger 1");

  EXPECT_NE(logger, nullptr);
  EXPECT_EQ(logger->getName(), "Test Logger 1");
}

// NOLINTNEXTLINE
TEST(LoggerRepositoryTests, canChangePattern) {
  auto logger = LoggerManager::registerLogger("Logger That Can Log");
  LoggerManager::configure("%v");
  logger->log(SeverityLevel::Critical, "Hello world!");
  logger->flush();
  this_thread::sleep_for(2s);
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
  auto mock_sink = make_unique<MockSink>("[%H:%M:%S:%e] %v");
  auto raw_ptr = mock_sink.get();
  auto sink_id = LoggerManager::addSink(move(mock_sink));

  EXPECT_CALL(*raw_ptr, sink_it(::testing::_, ::testing::_)).Times(1);
  auto logger = LoggerManager::registerLogger("Test Logger");
  logger->log(SeverityLevel::Critical, "Scary log info");
#ifdef ASYNC_LOGGING
  EXPECT_CALL(*raw_ptr, flush_it()).Times(::testing::AtLeast(1));
  logger->flush();
  // sleep for atleast twice the standard flush period to make sure msg is
  // flushed
  this_thread::sleep_for(2s);
#endif
  LoggerManager::removeSink(sink_id);
  logger->log(SeverityLevel::Critical, "More scary log info");
}
// NOLINTEND
