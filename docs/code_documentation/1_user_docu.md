# User documentation

## Generic Logging

### Initializing the LoggerManager

To start using this logging library, you must first initialise the `HaSLI::LoggerManager` BEFORE any loggers have called the register method. If this is not done, `HaSLI::LoggerManager::registerLogger(const std::string&)` method will throw `HaSLI::RepoNotSet` exception, this is to prevent changing repository during runtime. It is recommended to initialise the LoggerManager in your main entry function, like the `int main()` function, before any class or function that might register a logger. It is also recommended to call the `HaSLI::LoggerManager::terminate()` method to control when LoggerManager destruction happens, however this is not necessary, since LoggerManager resources will be deallocated at program exit.

To properly initialize the HaSLI::LoggerManager, you need a valid HaSLI::LoggerRepoInterface implementation, default one is provided in `HaSLL/SPD_LoggerRepository.hpp`, which uses [SPD-Log](https://github.com/gabime/spdlog) as it's base mechanism. Basic example of initialisation and termination is shown bellow.

```cpp
#include "HaSLL/SPD_LoggerRepository.hpp"

int main() {
  auto logger_repo = std::make_shared<HaSLL::SPD_LoggerRepository>();
  HaSLI::LoggerManager::initialise(logger_repo);

  // Your stuff goes here

  HaSLI::LoggerManager::terminate();
  return 0;
}
```

### Logging

To start logging, you first need to obtain a logger. There are two options to get one: by providing a string to name your logger, or by providing data type, that will used as the name of the logger. The former is generally used for logging within functions, while the latter is used as class specific logger. The functionality for obtaining the loggers is declared in `HaSLL/LoggerManager.hpp`, so to obtain a logger, you MUST include this header. 

If your requested logger already exists within the %Logger Repository, you will get that instance, instead of creating a new logger with duplicate name.  If you want to create a new instance, you will first have to call the `HaSLI::Logger::deregister()` method before trying to register it again.

Once you have a logger instance, you can log messages in two different ways: by using the generic method and specifying the SeverityLevel as well as your message, or by using a specialized method name (like `HaSLI::Logger::trace()` to log to HaSLI::SeverityLevel::TRACE) to indicate which SeverityLevel to log to.

If you use LoggerPtr as a class field, and you know that only one instance of said class exists and owns the only LoggerPtr, you do not need to explicitly call the `HaSLI::Logger::deregister()` method to cleanup logger resources. This will be done automatically, once the last LoggerPtr has been destroyed. 

#### Free logger example
```cpp
#include "HaSLL/SPD_LoggerRepository.hpp"

int main() {
  auto logger_repo = std::make_shared<HaSLL::SPD_LoggerRepository>();
  HaSLI::LoggerManager::initialise(logger_repo);
  auto logger = LoggerManager::registerLogger("Main");

  logger->info("Lets log something!");

  HaSLI::LoggerManager::terminate();
  return 0;
}
```

#### Class specific logger example
```cpp
#include "HaSLL/LoggerManager.hpp"

struct Example : public {
    Example() : 
        // this will create a logger that is name "Example"
        logger_(HaSLI::LoggerManager::registerTypedLogger(this)) {
        logger_->trace("Example()");
    }

    ~Example() {
        // You can log to HaSLI::SeverityLevel::TRACE level by using trace() method
        logger_->trace("~Example()");
    }

    void operator() (){
        // Or you can use the generic method
        logger_->log(HaSLI::SeverityLevel::INFO, "Log some informational message");
    }

private:
    HaSLI::LoggerPtr logger_;
}
```

If you prefer to split your class definition and declaration into source and header files, you can use the `HaSLL/Logger.hpp` header, which only defines the HaSLI::LoggerPtr, in your declaration file and move `HaSLL/LoggerManager.hpp` include into your definition. This way you will only expose Logger functionality to the users of your code, and hide the logger management functionality in your source file.

#### Definition.hpp
```cpp
#include "HaSLL/Logger.hpp"

struct Definition  {
    Definition();
    ~Definition();

    void operator() ();
    
private:
    HaSLI::LoggerPtr logger_;
}
```

#### Definition.cpp
```cpp
#include "Definition.hpp"
#include "HaSLL/LoggerManager.hpp"

Definition::Definition() : 
    logger_(HaSLI::LoggerManager::registerTypedLogger(this)) {
    logger_->trace("Definition()");
}

Definition::~Definition() {
    logger_->trace("~Definition()");
}

void Definition::operator() (){
    logger_->log(HaSLI::SeverityLevel::DEBUG, "Log some debug message");
}
```

### Global Logger Configuration

You can configure the global logging level (which HaSLI::SeverityLevel will be used to log messages, and which will be ignored) of every registered logger or the logged message format by using the `HaSLI::LoggerManager::configure()` methods. Take note, that changing the logged message format is specific to used your chosen HaSLI::LoggerRepoInterface implementation. Check how your pattern string must be formatted before setting it!

```cpp
#include "HaSLL/LoggerManager.hpp"

void changeLoggingPattern() {
    HaSLI::LoggerManager::configure("[%H:%M:%S:%e] %v");
}

void changeLoggingLevel() {
    HaSLI::LoggerManager::configure(HaSLI::SeverityLevel::CRITICAL);
}

void changeLoggingLevelAndPattern() {
    HaSLI::LoggerManager::configure(HaSLI::SeverityLevel::CRITICAL, 
        "[%H:%M:%S:%e] %v");
}
```

## SPD Log Specifics

### Configuring logging pattern

HaSLL::SPD_LoggerRepository accepts the following formatting flags

| flag | meaning| example |
| :------ | :-------: | :-----: |
|`%v`|The actual text to log|"some user text"|
|`%t`|Thread id|"1232"|
|`%P`|Process id|"3456"|
|`%n`|Logger's name|"some logger name"
|`%l`|The log level of the message|"debug", "info", etc|
|`%L`|Short log level of the message|"D", "I", etc|
|`%a`|Abbreviated weekday name|"Thu"|
|`%A`|Full weekday name|"Thursday"|
|`%b`|Abbreviated month name|"Aug"|
|`%B`|Full month name|"August"|
|`%c`|Date and time representation|"Thu Aug 23 15:35:46 2014"|
|`%C`|Year in 2 digits|"14"|
|`%Y`|Year in 4 digits|"2014"|
|`%D` or `%x`|Short MM/DD/YY date|"08/23/14"|
|`%m`|Month 01-12|"11"|
|`%d`|Day of month 01-31|"29"|
|`%H`|Hours in 24 format  00-23|"23"|
|`%I`|Hours in 12 format  01-12|"11"|
|`%M`|Minutes 00-59|"59"|
|`%S`|Seconds 00-59|"58"|
|`%e`|Millisecond part of the current second 000-999|"678"|
|`%f`|Microsecond part of the current second 000000-999999|"056789"|
|`%F`|Nanosecond part of the current second 000000000-999999999|"256789123"|
|`%p`|AM/PM|"AM"|
|`%r`|12 hour clock|"02:55:02 pm"|
|`%R`|24-hour HH:MM time, equivalent to %H:%M|"23:55"|
|`%T` or `%X`|ISO 8601 time format (HH:MM:SS), equivalent to %H:%M:%S|"23:55:59"|
|`%z`|ISO 8601 offset from UTC in timezone ([+/-]HH:MM)|"+02:00"|
|`%E`|Seconds since the epoch |"1528834770"|
|`%i`|Message sequence number (disabled by default - edit 'tweakme.h' to enable)|"1154"|
|`%%`|The % sign|"%"|
|`%+`|spdlog's default format|"[2014-10-31 23:46:59.678] [mylogger] [info] Some message"|
|`%^`|start color range (can be used only once)|"[mylogger] [info(green)] Some message"|
|`%$`|end color range (for example %^[+++]%$ %v) (can be used only once)|[+++] Some message|
|`%@`|Source file and line (use SPDLOG_TRACE(..), SPDLOG_INFO(...) etc.)|my_file.cpp:123|
|`%s`|Basename of the source file (use SPDLOG_TRACE(..), SPDLOG_INFO(...) etc.)|my_file.cpp|
|`%g`|Full path of the source file (use SPDLOG_TRACE(..), SPDLOG_INFO(...) etc.)|/some/dir/my_file.cpp|
|`%#`|Source line (use SPDLOG_TRACE(..), SPDLOG_INFO(...) etc.)|123|
|`%!`|Source function (use SPDLOG_TRACE(..), SPDLOG_INFO(...) etc. see tweakme for pretty-print)|my_func|
|`%o`|Elapsed time in milliseconds since previous message|00456|
|`%i`|Elapsed time in microseconds since previous message|00456|
|`%u`|Elapsed time in nanoseconds since previous message|11456|
|`%O`|Elapsed time in seconds since previous message|00004|

### Adding new log sinks

HaSLL::SPD_LoggerRepository also allows users to implement custom SinkInterface instances and add them to the %Logger Repository at runtime. To do this you need to provide the `void sink(std::string)` or `void sink(const spdlog::details::log_msg&)` and `void flush()` function implementations as well as base logging pattern to HaSLL::SPD_SinkInterface class.

```cpp 
auto repo = dynamic_pointer_cast<HaSLL::SPD_LoggerRepository>(HaSLI::LoggerManager::getRepo());
```

When creating aliases or instances of HaSLL::SPD_SinkInterface class do not forget to handle asynchronous logging configuration by checking the ASYNC_LOGGING definition. 

#### ErrorSink.hpp
```cpp
#include "HaSLL/SPD_SinkInterface.hpp"

#include <iostream>
#include <functional>

void sinkIt(SeverityLevel level, string msg) {
  if (level == SeverityLevel::ERROR || 
      level == SeverityLevel::CRITICAL) {
        std::cerr << msg;
    }
}

void flushIt(){
     std::cerr << std::flush;
}

static constexpr auto FORMATTING_PATTERN = "[%H:%M:%S:%e] %v";

#ifdef ASYNC_LOGGING
    using ErrorSinkPtr = std::make_shared<HaSLL::SPD_SinkInterface_mt>(
        FORMATTING_PATTERN,
        std::bind(&sinkIt, std::placeholders::_1, std::placeholders::_2),
        std::bind(&flushIt));
#else
    using ErrorSinkPtr = std::make_shared<HaSLL::SPD_SinkInterface_st>(
        FORMATTING_PATTERN,
        std::bind(&sinkIt, std::placeholders::_1, std::placeholders::_2),
        std::bind(&flushIt));
#endif
```

Once you have HaSLL::SPD_SinkInterface implementation, you can register it by calling HaSLL::SPD_LoggerRepository::registerSink() method. 

#### main.cpp
```cpp
#include "HaSLL/SPD_LoggerRepository.hpp"
#include "ErrorSink.hpp"

int main() {
  auto logger_repo = std::make_shared<HaSLL::SPD_LoggerRepository>();
  HaSLI::LoggerManager::initialise(logger_repo);
  auto logger = LoggerManager::registerLogger("Main");
  logger_repo->registerSink(ErrorSinkPtr());

  logger->info("Lets log something!");
  logger->error("Log into ErrorSink!");

  HaSLI::LoggerManager::terminate();
  return 0;
}
```

If you do not have access to HaSLL::SPD_LoggerRepository instance and you are sure, that your HaSLI::LoggerManager is using HaSLL::SPD_LoggerRepository as its HaSLI::LoggerRepoInterface implementation, you can obtain it by calling `HaSLI::LoggerManager::getRepo()` and casting the pointer into HaSLL::SPD_LoggerRepository.

```cpp 
#include "HaSLL/SPD_LoggerRepository.hpp"
#include "ErrorSink.hpp"

void addErrorSink(){
    auto repo = dynamic_pointer_cast<HaSLL::SPD_LoggerRepository>(
        HaSLI::LoggerManager::getRepo());
    repo->registerSink(ErrorSinkPtr());
}
```