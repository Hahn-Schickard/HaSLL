#include "LoggerRepository.hpp"

using namespace std;
using namespace HaSLL;

int main() {

  auto logger = LoggerRepository::getInstance().registerLoger("EXAMPLE_LOGGER");

  logger->log(SeverityLevel::TRACE, "Welcome to a frontend for spdlog!");
  logger->log(SeverityLevel::ERROR, "Some error message with arg: {}", 1);
  logger->log(SeverityLevel::WARNNING, "Easy padding in numbers like {:08d}",
              12);
  logger->log(SeverityLevel::CRITICAL,
              "Support for int: {0:d};  hex: {0:x};  oct: {0:o}; bin: {0:b}",
              42);
  logger->log(SeverityLevel::INFO, "Support for floats {:03.2f}", 1.23456);
  logger->log(SeverityLevel::INFO, "Positional args are {1} {0}..", "too",
              "supported");
  logger->log(SeverityLevel::DEBUG, "{:<30}", "left aligned");

  exit(0);
}