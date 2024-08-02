# User documentation

## Generic Logging

### Initializing the LoggerManager

To start using this logging library, you must first initialise the `HaSLL::LoggerManager` BEFORE any loggers have called the register method. If this is not done, `HaSLL::LoggerManager::registerLogger(const std::string&)` method will throw `HaSLL::RepoNotSet` exception, this is to prevent changing repository during runtime. It is recommended to initialise the LoggerManager in your main entry function, like the `int main()` function, before any class or function that might register a logger. It is also highly recommended to call the `HaSLL::LoggerManager::terminate()` method to control when LoggerManager destruction happens. On Linux systems this is not necessary, since LoggerManager resources will be deallocated at program exit, however on Windows systems this could lead to a SEGFAULT due to a known bug in [`std::condition_variable::notify_one()`]( https://github.com/gabime/spdlog/issues/2406) implementation.

To properly initialize the HaSLL::LoggerManager, you need a valid HaSLL::LoggerRepoInterface implementation, default one is provided in `HaSLL/SPD_LoggerRepository.hpp`, which uses [SPD-Log](https://github.com/gabime/spdlog) as it's base mechanism. Basic example of initialisation and termination is shown bellow.

```cpp
#include "HaSLL/LoggerManager.hpp"

int main() {
  HaSLL::LoggerManager::initialise(makeDefaultRepository());

  // Your stuff goes here

  HaSLL::LoggerManager::terminate();
  return 0;
}
```

### Logging

To start logging, you first need to obtain a logger. There are two options to get one: by providing a string to name your logger, or by providing data type, that will used as the name of the logger. The former is generally used for logging within functions, while the latter is used as class specific logger. The functionality for obtaining the loggers is declared in `HaSLL/LoggerManager.hpp`, so to obtain a logger, you MUST include this header.

If your requested logger already exists within the %Logger Repository, you will get that instance, instead of creating a new logger with duplicate name.  If you want to create a new instance, you will first have to call the `HaSLL::Logger::deregister()` method before trying to register it again.

Once you have a logger instance, you can log messages in two different ways: by using the generic method and specifying the SeverityLevel as well as your message, or by using a specialized method name (like `HaSLL::Logger::trace()` to log to HaSLL::SeverityLevel::Trace) to indicate which SeverityLevel to log to.

If you use LoggerPtr as a class field, and you know that only one instance of said class exists and owns the only LoggerPtr, you do not need to explicitly call the `HaSLL::Logger::deregister()` method to cleanup logger resources. This will be done automatically, once the last LoggerPtr has been destroyed.

#### Free logger example
```cpp
#include "HaSLL/LoggerManager.hpp"

int main() {
  HaSLL::LoggerManager::initialise(makeDefaultRepository());
  auto logger = LoggerManager::registerLogger("Main");

  logger->info("Lets log something!");

  HaSLL::LoggerManager::terminate();
  return 0;
}
```

#### Class specific logger example
```cpp
#include "HaSLL/LoggerManager.hpp"

struct Example : public {
    Example() :
        // this will create a logger that is name "Example"
        logger_(HaSLL::LoggerManager::registerTypedLogger(this)) {
        logger_->trace("Example()");
    }

    ~Example() {
        // You can log to HaSLL::SeverityLevel::Trace level by using trace() method
        logger_->trace("~Example()");
    }

    void operator() (){
        // Or you can use the generic method
        logger_->log(HaSLL::SeverityLevel::Info, "Log some informational message");
    }

private:
    HaSLL::LoggerPtr logger_;
}
```

If you prefer to split your class definition and declaration into source and header files, you can use the `HaSLL/Logger.hpp` header, which only defines the HaSLL::LoggerPtr, in your declaration file and move `HaSLL/LoggerManager.hpp` include into your definition. This way you will only expose Logger functionality to the users of your code, and hide the logger management functionality in your source file.

#### Definition.hpp
```cpp
#include "HaSLL/Logger.hpp"

struct Definition  {
    Definition();
    ~Definition();

    void operator() ();

private:
    HaSLL::LoggerPtr logger_;
}
```

#### Definition.cpp
```cpp
#include "Definition.hpp"
#include "HaSLL/LoggerManager.hpp"

Definition::Definition() :
    logger_(HaSLL::LoggerManager::registerTypedLogger(this)) {
    logger_->trace("Definition()");
}

Definition::~Definition() {
    logger_->trace("~Definition()");
}

void Definition::operator() (){
    logger_->log(HaSLL::SeverityLevel::Debug, "Log some debug message");
}
```

### Global Logger Configuration

You can configure the global logging level (which HaSLL::SeverityLevel will be used to log messages, and which will be ignored) of every registered logger or the logged message format by using the `HaSLL::LoggerManager::configure()` methods. Take note, that changing the logged message format is specific to used your chosen HaSLL::LoggerRepoInterface implementation. Check how your pattern string must be formatted before setting it!

```cpp
#include "HaSLL/LoggerManager.hpp"

void changeLoggingPattern() {
    HaSLL::LoggerManager::configure("[%H:%M:%S:%e] %v");
}

void changeLoggingLevel() {
    HaSLL::LoggerManager::configure(HaSLL::SeverityLevel::Critical);
}

void changeLoggingLevelAndPattern() {
    HaSLL::LoggerManager::configure(HaSLL::SeverityLevel::Critical,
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

HaSLL::LoggerManager also allows users to implement custom SinkInterface instances and add them to the %Logger Repository at runtime. To do this you need implement HaSLL::SinkInterface interface.

#### ErrorSink.hpp
```cpp
#include "HaSLL/SinkInterface.hpp"

struct CustomSink : public HaSLL:SinkInterface {
  CustomSink() : SinkInterface(""){}

  void sink_it(const std::string& msg, SeverityLevel level) override {
      if (level == SeverityLevel::Error || level == SeverityLevel::Critical) {
    // @attention It is not a good idea to use a cout/cerr stream in Custom sink
    // implementations, since these streams are used when Log to Standard Output
    // is activated, but for simplicities sake, we use it here as an example.
    // Take note, it is even worse idea when using Async logging, since a data
    // race could cause a seg fault
    std::cerr << "Error Sink: " << msg;
  }
  }

  void flush_it() override{
    std::cerr << std::flush;
  }
};
```

Once you have HaSLL::SinkInterface implementation, you can register it by calling HaSLL::LoggerManager::addSink() method.

#### main.cpp
```cpp
#include "HaSLL/LoggerManager.hpp"
#include "ErrorSink.hpp"

int main() {
  HaSLL::LoggerManager::initialise(makeDefaultRepository());
  auto logger = HaSLL::LoggerManager::registerLogger("Main");
  HaSLL::LoggerManager::addSink(std::make_unique<CustomSink>(pattern_));

  logger->info("Lets log something!");
  logger->error("Log into ErrorSink!");

  HaSLL::LoggerManager::terminate();
  return 0;
}
```
