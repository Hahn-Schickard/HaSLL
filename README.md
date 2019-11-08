![logo](docs/code_documentation/hs_logo.png)

# HaSLL - Hahn-Schickard Logging Library for Cpp

## Brief description

HaSLL - Hahn-Schickard Logging Library for Cpp is a logger front-end with some filesystem management utilities. Mainly, this library functions as a wrapper for [SPD-Log](https://github.com/gabime/spdlog) with directory path creation. 

## Usage

```cpp
auto logger = LoggerRepository::getInstance().registerLoger("YOUR_NEW_LOGER_NAME");

logger->log(SeverityLevel::TRACE, "Welcome to a frontend for spdlog!");
logger->log(SeverityLevel::ERROR, "Some error message with arg: {}", 1);
logger->log(SeverityLevel::WARNNING, "Easy padding in numbers like {:08d}", 12);
logger->log(SeverityLevel::CRITICAL, "Support for int: {0:d};  hex: {0:x};  oct: {0:o}; bin: {0:b}", 42);
logger->log(SeverityLevel::INFO, "Support for floats {:03.2f}", 1.23456);
logger->log(SeverityLevel::INFO, "Positional args are {1} {0}..", "too", "supported");
logger->log(SeverityLevel::DEBUG, "{:<30}", "left aligned");
```

### Dependencies
This library is self containing and requires no extra dependencies
