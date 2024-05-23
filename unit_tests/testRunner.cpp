#include "LoggerManager.hpp"
#include "gtest/gtest.h"

#include <filesystem>
#include <memory>

using namespace std;
using namespace HaSLL;

int main(int argc, char** argv) {
  auto test_config =
      filesystem::current_path().append("testConfig.json").string();
  LoggerManager::initialise(makeDefaultRepository(test_config));

  testing::InitGoogleTest(&argc, argv);
  auto status = RUN_ALL_TESTS();

  LoggerManager::terminate();

  return status;
}
