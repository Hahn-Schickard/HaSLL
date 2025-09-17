#include "LoggerManager.hpp"

#include <filesystem>
#include <fstream>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <iostream>
#include <thread>

extern std::filesystem::path execute_dir;

namespace HaSLL::testing {
using namespace std;
using namespace std::filesystem;

struct MockSink : public SinkInterface {
  MockSink(const string& pattern) : pattern_(pattern) {
    ON_CALL(*this, pattern).WillByDefault(::testing::Return(pattern_));
  }

  MOCK_METHOD(void, sink_it, (const string&, SeverityLevel), (override));
  MOCK_METHOD(void, flush_it, (), (override));
  MOCK_METHOD(string, pattern, (), (const override));

private:
  string pattern_;
};

TEST(LoggerRepositoryTests, canRegisterLogger) {
  // set global severity level to warning so info messages are not logged
  LoggerManager::configure(SeverityLevel::Warning);
  auto logger = LoggerManager::registerLogger("Test Logger 1");

  EXPECT_NE(logger, nullptr);
  EXPECT_EQ(logger->getName(), "Test Logger 1");
}

TEST(LoggerRepositoryTests, canChangePattern) {
  auto logger = LoggerManager::registerLogger("Logger That Can Log");
  LoggerManager::configure("%v");

  logger->log(SeverityLevel::Critical, "Hello world!");
  logger->flush();
  this_thread::sleep_for(2s);

  auto logfile_loc = execute_dir / path("testing/test.log");
  EXPECT_TRUE(exists(logfile_loc));

  ifstream logfile(logfile_loc.string());
  string logged_msg;
  getline(logfile, logged_msg);
  logfile.close();

  EXPECT_EQ(logged_msg, "Hello world!");
}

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

TEST(LoggerRepositoryTests, canRegisterAndDeregisterTypedLogger) {
  auto* loggable_class = new ClassWithLogging();

  EXPECT_NE(loggable_class->logger, nullptr);
  EXPECT_EQ(
      loggable_class->logger->getName(), "HaSLL::testing::ClassWithLogging");

  delete loggable_class;
  EXPECT_THROW(LoggerManager::getLogger("HaSLL::testing::ClassWithLogging"),
      out_of_range);
}

TEST(LoggerRepositoryTests, canRegisterAndDeregisterSink) {
  auto mock_sink = make_shared<MockSink>("[%H:%M:%S:%e] %v");
  EXPECT_CALL(*mock_sink, pattern()).Times(1);

  auto sink_id = LoggerManager::addSink(mock_sink);
  auto logger = LoggerManager::registerLogger("Test Logger");

  EXPECT_CALL(*mock_sink, sink_it(::testing::_, ::testing::_)).Times(1);
  logger->log(SeverityLevel::Critical, "Scary log info");
#ifdef ASYNC_LOGGING
  EXPECT_CALL(*mock_sink, flush_it()).Times(::testing::AtLeast(1));
  logger->flush();
  // sleep for atleast twice the standard flush period to make sure msg is
  // flushed
  this_thread::sleep_for(2s);
#endif
  LoggerManager::removeSink(sink_id);
  logger->log(SeverityLevel::Critical, "More scary log info");
}
} // namespace HaSLL::testing
