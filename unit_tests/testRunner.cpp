#include "LoggerManager.hpp"
#include "gtest/gtest.h"

#include <filesystem>
#include <memory>

using namespace std;
using namespace std::filesystem;
using namespace HaSLL;

int main(int argc, char** argv) {
  auto exe_location = canonical(path(argv[0])).parent_path();
  auto test_config = exe_location / path("testConfig.json");
  LoggerManager::initialise(makeDefaultRepository(test_config.string()));

  testing::InitGoogleTest(&argc, argv);
  auto status = RUN_ALL_TESTS();

  LoggerManager::terminate();

  return status;
}
