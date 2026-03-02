# Changelog
# [0.4.4] - 2026.03.02
### Added
 - export macro generation

### Changed 
 - fmt dependency to v12.1
 - spdlog dependency to v1.17
 - public Logger class methods to be exported 
 - public LoggerManager class methods to be exported 
 - public LoggerRepoInterface class methods to be exported 
 - public SinkInterface class methods to be exported 
 - RepoNotSet exception to be exported
 - `std::string toString(SeverityLevel level)` method to be exported
 - `void HaSLL::Logger::log()` method to use runtime checks for base 
 message instead of compile time checks  

# [0.4.3] - 2025.09.18
### Fixed 
 - fmt package not being forwarded in conan package
 - `ENABLE_ASYNC_LOGGING` not being used by the conan recipe
 - conan recipe exports

### Changed
 - spdlog to v1.15
 - spdlog dependency to be invisible
 - nlohmann_json to v3.12
 - nlohmann_json dependency to be invisible
 - gtest to v1.17
 - gtest dependency to be compiled as a shared lib
 - `LoggerManager::addSink()` to accept const ref
 - `LoggerRepoInterface::addSink()` to accept const ref
 - `SPD_LoggerRepository::addSink()` to accept const ref
 - `SPD_Logger::addSink()` to accept const ref
 - `SPD_Sink` implementation to directly store `SinkInterfacePtr`

### Added
 - compiler hardening options
 - `Logger::try_log(...)` method

# [0.4.2] - 2025.05.23
### Fixed
 - Singlethreaded `SPD_Logger` ctor

### Changed 
 - gtest to v1.16

### Removed
 - Threadsafe_Containers dependency

# [0.4.1] - 2025.02.18
### Added
 - override specifier to ` ~SPD_LoggerRepository()`
 - final specifier to virtual Example methods

### Changed 
 - `Logger::Deregistrator` typedef into `std::function` alias
 - `Logger(const std::string& name, Deregistrator deregistrator)` into `Logger(const std::string& name, const Deregistrator& deregistrator)`
 - `Logger::deregister()` to be const
 - `LoggerPtr LoggerRepoInterface::registerLogger(const std::string&, Logger::Deregistrator)` into `LoggerPtr LoggerRepoInterface::registerLogger(const std::string&, const Logger::Deregistrator&)`
 - `DIR_SPECIFIER` macro in sources/Library/SPD_LoggerRepository.cpp to `constexpr std::string_view`
 - `SPD_LoggerRepository::deregisterLogger(const string&)`, `SPD_LoggerRepository::addSink(SinkInterfacePtr&&)`, `SPD_LoggerRepository::removeSink(size_t)`, `SPD_LoggerRepository::getLogger(const string&)`, `SPD_LoggerRepository::getLoggers()`  to use `scoped_lock` instead of `lock_guard<mutex>`
 - `SPD_Sink(const std::string&, Sinker, Flusher)` to `SPD_Sink(const std::string&, const Sinker&, const Flusher&)`
 - `RepoNotSet(const std::string&)`, `SinkInterface(const std::string&)`, `SPD_LoggerRepository(const SPD_Configuration&)`, `SPD_LoggerRepository(const std::string&)`, `CustomSink_Example(const std::string&)`, `GlobalPattern_Example(const LoggerPtr&)`, `TestRAIIClass(int)` ctors to use explicit specifier

### Removed 
 - `Logger(const Logger&)` ctor

# [0.4.0] - 2024.08.02
### Added 
 - windows support 
 - `SeverityLevel.hpp` file
 - `SinkInterface` class
 - `SinkInterface .hpp` file
 - `size_t LoggerManager::addSink(SinkInterfacePtr&& sink)` method
 - `void LoggerManager::removeSink(size_t)` method 
 - `SPD_LoggerRepository::addSink(SinkInterfacePtr&& sink)` method
 - `SPD_LoggerRepository::removeSink(size_t)` method
 - `LoggerRepoPtr HaSLL::makeDefaultRepository()` function
 - `LoggerRepoPtr HaSLL::makeDefaultRepository(const std::string& config_filepath)` function

### Changed
 - `SeverityLevel` enum values to camel case
 - `SeverityLevel` enum to be in it's own file
 - `void configure(SeverityLevel)` to `void setLevel(SeverityLevel)`
 - `includes/Interface/Logger.hpp` to `includes/Logger.hpp`
 - `LoggerManager::initialise(LoggerRepoPtr repo)` to `LoggerManager::initialise(LoggerRepoPtr&& repo)`
 - `LoggerRepoPtr LoggerManager::getRepo()` to `const LoggerRepoInterface* LoggerManager::getRepo()`
 - `SPD_Logger` to be private
 - `SPD_Logger` to use `weak_ptr<HaSLL::Logger>` instead of `HaSLL::LoggerPtr`
 - `SPD_Logger` ctor to use `const std::unordered_map<size_t, SinkPtr>&` instead of `std::vector<SinkPtr>`
 - `SPD_LoggerRepository` to be private
 - `SPD_LoggerRepository::deregisterLogger()` to use `lock_guard`
 - `SPD_LoggerRepository::getLogger()` to use `lock_guard`
 - `SPD_LoggerRepository::getLoggers()` to use `lock_guard`
 - `SPD_Sink` to be private
 - fmt dependency to be transient

### Removed
 - `HaSLI` namespace
 - `includes/Interface` directory
 - `includes/Library` directory

### Fixed
 - `LoggerManager::terminate()` not catching exceptions
 - `~SPD_LoggerRepository()` not leaking sinks after shutdown

## [0.3.9] - 2024.04.22
### Changed
 - spdlog to v1.13
 - spdlog libs and deps to be transparent

### Removed
 - explicit fmt dependency

## [0.3.8] - 2023.07.28
### Removed 
 - code coverage hooks from conan package 
 - `nlohmann_json` **headers** and **libs** requires

## [0.3.7] - 2023.07.19
### Changed
 - conan recipe to use conan v2 syntax
 - CMake requirement to 3.24
 - conan cmake integration to use conan v2 engine

## [0.3.6] - 2023.06.26
### Changed
 - `Logger::getName()` to be const
 - `Logger::log()` to be const
 - `Logger::flush()` to be const
 - `Logger::critical()` to be const
 - `Logger::error()` to be const
 - `Logger::warning()` to be const
 - `Logger::info()` to be const
 - `Logger::debug()` to be const
 - `Logger::trace()` to be const
 - `DEFAULT_LOGFILE_NAME` to be `logfile.log`
 - `createDirectoryTree()` function in **SPD_LoggerRepository.cpp** to use relative paths based of executable location
 - Threadsafe_Containers dependency to 0.8

## [0.3.5] - 2022.03.24
### Changed
 - Threadsafe_Containers dependency to 0.7

## [0.3.4] - 2022.11.30
### Changed
 - `~SPD_Logger()` to call `spdlog::drop()` to remove logger registry reference
  
## [0.3.3] - 2022.11.15
### Changed
 - `Logger::Logger()` to use `const string&` instead of `string` 
 - added **virtual** specifier to `~Logger()`
 - `Dergistrator` definition into a simple C callback
 - `Dergistrator` lambda into C callback in `LoggerManager::registerLogger()`
 - `LoggerRepositoryTests.canChangePattern` unit test to always wait after explicit flush call
 - Integration test so it focuses on testing instead of example showcase
 - Integration test to always print success/failure messages

### Fixed
 - single threaded logger instantiation in `SPD_Logger::SPD_Logger()`
 - single threaded sink instantiation in `LoggerRepositoryTests.canChangePattern` unit test

### Added
 - `void printException()` in *example.c* to showcase nested exception handling

## [0.3.2] - 2022.11.02
### Changed
 - `~SPD_LoggerRepository()` to be explicitly defined
 - `~SPD_LoggerRepository()` to catch and suppress all errors in it's dtor
 - `~SPD_Logger()` to use `spd::logger` implementation to log dtor message, instead of abstract implementation
 - `~SPD_Logger()` to catch and suppress all errors in it's dtor

### Added
 - `void printException(const std::exception& e, int level = 0)` to handle nested exceptions
 - `cmake-variants.yaml` config for .vscode cmake plugin 

### Fixed
 - Typos in contribution rules

## [0.3.1] - 2022.09.28
### Added 
 - Threadsafe implementation of SharedPtr
 - `ENABLE_ASYNC_LOGGING` CMake definition to conan package
 - `ASYNC_LOGGING` Preprocessor macro definition to conan package 
 
## [0.3.0] - 2022.09.07
### Added
 - fmt v7.1.3 dependency
 - user documentation
 - developer documentation
 - Library directory
 - Interface directory
 - static LoggerManager class
 - LoggerRepoInterface class

### Changed
 - code formatting rules
 - code linting rules
 - Contribution guide
 - Logger.hpp into an interface
 - ConfigSerializer into SPD_COnfigSerializer
 - Configuration into SPD_Configuration
 - old Logger implementation into SPD_Logger
 - old LoggerRepository into SPD_LoggerRepository
 - SeverityLevel to be defined in Logger.hpp
 - SeverityLevel.hpp into SPD_SeverityLevel.hpp
 - SinkInterface into SPD_SinkInterface
 - built target names

### Removed
 - license file from conan package
 - notice file from conan package
 - LoggerRepository::initialise()
 - LoggerRepository::getLogger()
 - LoggerRepository::registerTypedLoger()
 - LoggerRepository::getTypeName()
 - LoggerRepository::getInstance()

## [0.2.2] - 2020.07.16
### Added
 - Configuration.hpp
 - SeverityLevel.hpp
 - initialize method for LoggerRepository
 - exception throwing when failed to deserialize a configuration file
 - move constructor and operator

### Changed
 - split Utility.hpp into Configuration.hpp and SeverityLevel.hpp
 - how initial LoggerRepository setup is done
 - how Singleton implementation is instantiated
 - LoggerRepositoryTests
 - ConfigurationParserTests
 - README.md with new usage

### Removed
 - Utility.hpp

## [0.2.1] - 2020.07.15
### Added
 - License type to conan package tags
 - Test case for LoggerRepository with a custom config file

### Changed
 - Notice file to include gtest, gmock, json dependencies
 - Test caller in conanfile.py
 - string filepaths to c++17 filepaths in unit tests

### Removed
 - Unused amalgam website image

## [0.2.0] - 2020.07.13
### Added
 - Conan package handling
 - Custom sink interface
 - Thread count to json config
 - Max message queue size to json config
 - AUTHORS
 - LICENSE
 - NOTICE
 - conanfile.txt
 - conan_install cmake module
 - Preprocessor definitions to all of the cmake targets
 - Sink registration to loggers
 - Flushing period setting
 - Test coverage

### Changed
 - CMakeLists.txt to fit with conan package handling
 - README to explain conan usage
 - Tests structure
 - utilities directory
 - includes directory
 - clang-format to use LLVM standard
 - Logger configuration, to use thread count and queue size from the json configuration
 - Logger registry mutex implementations
 - Example structure
 - Example main call
 - Reworked utility scripts into python
 - Updated amalgam website
 - Updated doxygen documentation theme
 - CONTRIBUTING.md
 - .gitignore with __pycache and public dir
 - .gitlab-ci.yml with new utilities

### Removed
 - ExternalProjectAdd module
 - Direct GoogleTests Dependency through ExternalProjectAdd module
 - Direct Nlohman JSON Dependency through ExternalProjectAdd module
 - Direct SPD Log Dependency through ExternalProjectAdd module
 - Bash scripts in utility dir

## [0.1.47] - 2019-12-05
### Added
 - RAII Example
 - Templated registration Example

## [Initial Commit] - 2020.02.06
### Added
 - Moved the Device builder part from the Information Model Manager
 - Changelog
 - Authors
 - License placeholder
 - Readme
 - conan package support
 - Device Test Suite
 - Indexed search within DeviceImplementation

### Changed
 - DeviceElementGroup getSubelement method
 - DeviceBuilder
 - Cmake target name to Device_Builder

### Removed
 - Old test cases
 - DeviceElementGroup findSubelement method
