#include "LoggerManager.hpp"
#include "SPD_LoggerRepository.hpp"
#include "gtest/gtest.h"

#include <filesystem>
#include <memory>

using namespace std;
using namespace HaSLL;
using namespace HaSLI;

int main(int argc, char** argv) {
  auto test_config =
      filesystem::current_path().append("testConfig.json").string();
  auto logger_repo = make_shared<SPD_LoggerRepository>(test_config);
  LoggerManager::initialise(logger_repo);

  testing::InitGoogleTest(&argc, argv);
  auto status = RUN_ALL_TESTS();

  LoggerManager::terminate();

  return status;
}
