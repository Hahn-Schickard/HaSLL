[![pipeline status](https://git.hahn-schickard.de/software-sollutions/application-enginnering/internal/hasll/badges/master/pipeline.svg)](https://git.hahn-schickard.de/software-sollutions/application-enginnering/internal/hasll/-/commits/master)
[![coverage report](https://git.hahn-schickard.de/software-sollutions/application-enginnering/internal/hasll/badges/master/coverage.svg)](https://git.hahn-schickard.de/software-sollutions/application-enginnering/internal/hasll/-/commits/master)

<img src="docs/code_documentation/vendor-logo.png" alt="logo" width="200"/>

# HaSLL - Hahn-Schickard Logging Library for Cpp

- [Brief description](#brief-description)
- [Conan Packaging](#conan-packaging)
  - [Pacakge structure](#pacakge-structure)
  - [Package usage](#package-usage)
  - [Package dependencies](#package-dependencies)
- [Library Usage](#library-usage)
  - [Examples](#examples)
  - [Standard calls](#standard-calls)
  - [Logging pattern format](#logging-pattern-format)
  - [Pattern flags](#pattern-flags)
  - [Text Alignment](#text-alignment)
  - [Custom sinks](#custom-sinks)
- [Requirements](#requirements)

## Brief description

HaSLL - Hahn-Schickard Logging Library for Cpp is a logger front-end with some filesystem management utilities. Mainly, this library functions as a wrapper for [SPD-Log](https://github.com/gabime/spdlog) with directory path creation. 

# Conan Packaging 

This project is packaged with [Conan Package Manager](https://conan.io), the recepie can be found at [TBD](TBD) index. All depenencies are built and installed via *conan package manager* by calling a custom [conan_install.cmake](cmake/conan_install.cmake) cmake module, which allows the contributers/users to use the typical cmake workflow:

```ssh
mkdir build && cd build
cmake ..
```

## Pacakge structure

This package uses cmake **install** functionality with **GNUInstallDirs** module for the standard directory layout structure and follows the standard layout for [cmake_paths](https://docs.conan.io/en/latest/integrations/build_system/cmake/cmake_paths_generator.html) and [cmake_find_package](https://docs.conan.io/en/latest/integrations/build_system/cmake/cmake_find_package_generator.html?highlight=cmake_find_package) generators. Required [SPD-Log](https://github.com/gabime/spdlog) and [fmt](https://github.com/fmtlib/fmt) dependnecies are packaged into the final package via header-only inludes, to simplify the use of prebuilt packages. 

```
[PKG_ROOT]              -- cmake and conan meta information
    |__ include         -- public header files
    |__ lib             -- compiled binary files
    |__ share           -- independant data from the package 
        |__ info        -- Readme and Changelog
        |__ locale      -- example configuration
        |__ doc         -- code documentation
```

## Package usage

>> ### **TAKE NOTE!** 
>> You need to have access to Hahn-Schickard's Artifactory server to leverage this functionality!

To use this package with standard configuration within your project add the following line to your `conanfile.txt` **[requires]** section: 

```
HaSLL/[VERSION_TAG]@hahn-schickard/stable
```

If you desire to change some of the configuration options, please add the desired line to your `conanfile.txt` **[options]** section: 

```
HaSLL:shared = [True||False]
HaSLL:fPIC = [True||False]
HaSLL:async_logging = [True||False]
```

These options have the following meaning: 

* `shared` - creates a dynamically linked library (`.so` for Linux `.dll` for Windows systems)
* `fPIC` - enables position-independant code generation
* `async_logging` - enables multi-threaded logging

## Package dependencies 

* [SPD-Log](https://github.com/gabime/spdlog) - main logging framework
* [Nlohmann JSON](https://github.com/nlohmann/json) - deserialization for configuration files
* [GTest](https://github.com/google/googletest) - main testing framework

# Library Usage

## Examples

Various examples can be found under [Examples](sources/Example/Examples) directory. All of the Examples are built as a seperate unit and can be run on its own by calling the [run()](https://git.hahn-schickard.de/software-sollutions/application-enginnering/internal/hasll/-/blob/conan_rework/sources/Example/Examples/ExampleInterface.hpp#L15) method. All of the examples can be seen in action by running the [Example](sources/Example/main.cpp) executable.

## Standard calls

```cpp
LoggerRepository::initialise("exampleConfig.json");
auto logger = LoggerRepository::getInstance().registerLoger("YOUR_NEW_LOGER_NAME");

logger->log(SeverityLevel::TRACE, "Welcome to a frontend for spdlog!");
logger->log(SeverityLevel::ERROR, "Some error message with arg: {}", 1);
logger->log(SeverityLevel::WARNNING, "Easy padding in numbers like {:08d}", 12);
logger->log(SeverityLevel::CRITICAL, "Support for int: {0:d};  hex: {0:x};  oct: {0:o}; bin: {0:b}", 42);
logger->log(SeverityLevel::INFO, "Support for floats {:03.2f}", 1.23456);
logger->log(SeverityLevel::INFO, "Positional args are {1} {0}..", "too", "supported");
logger->log(SeverityLevel::DEBUG, "{:<30}", "left aligned");
```

## Logging pattern format

Logging pattern configuration is directly linked to [spdlog](https://github.com/gabime/spdlog) implementation, for reference check [Custom formating](https://github.com/gabime/spdlog/wiki/3.-Custom-formatting), in spdlog wiki. 

Our implementation only supprots global pattern changing, and can only be set throught LoggerRepository: 

```cpp 
LoggerRepository::getInstance().configure_pattern("*** [%H:%M:%S %z] [thread %t] %v ***")
```

### Pattern flags
Pattern flags are in the form of ```%flag``` and resembles the [strftime](http://www.cplusplus.com/reference/ctime/strftime/) function:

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

## Text Alignment
Each pattern flag can can be aligned by prepending a width number(upto 64).

Use`-`(left align) or `=` (center align) to control the align side:

| align | meaning| example | result|
| :------ | :-------: | :-----: |  :-----: |
|`%<width><flag>`|Align to the right|`%8l`|"&nbsp;&nbsp;&nbsp;&nbsp;info"|
|`%-<width><flag>`|Align to the left|`%-8l`|"info&nbsp;&nbsp;&nbsp;&nbsp;"|
|`%=<width><flag>`|Align to the center|`%=8l`|"&nbsp;&nbsp;info&nbsp;&nbsp;"|

## Custom sinks 
This library allows to set a custom log message sink by implementing the `spdlog::base_sink` interface and exposing it as a fully implemented class which takes in two function pointers which implement the [sink_it_(const details::log_msg &msg)](https://github.com/gabime/spdlog/blob/v1.x/include/spdlog/sinks/base_sink.h#L36) and [flush_()](https://github.com/gabime/spdlog/blob/v1.x/include/spdlog/sinks/base_sink.h#L37) methods from SPDLog library. An Example of this implementation can be found in our examples list, within [CustomSink_Example.hpp](sources/Example/Examples) example or at [SPD Log Wiki](https://github.com/gabime/spdlog/wiki/4.-Sinks#implementing-your-own-sink). 

# Requirements
* [Python 3.7](https://www.python.org/downloads/release/python-370/)
* [conan](https://docs.conan.io/en/latest/installation.html)
* [cmake](https://cmake.org/)