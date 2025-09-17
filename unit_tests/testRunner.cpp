#include "LoggerManager.hpp"
#include "gtest/gtest.h"

#include <filesystem>
#include <memory>

using namespace std;
using namespace std::filesystem;
using namespace HaSLL;
filesystem::path execute_dir = {};

int main(int argc, char** argv) {
  execute_dir = canonical(path(argv[0])).parent_path();
  auto test_config = execute_dir / path("testConfig.json");
  LoggerManager::initialise(makeDefaultRepository(test_config.string()));

  testing::InitGoogleTest(&argc, argv);
  auto status = RUN_ALL_TESTS();

  LoggerManager::terminate();

  return status;
}
