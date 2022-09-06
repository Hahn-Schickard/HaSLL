# Developer documentation

## Implementing a custom logging mechanism

To implement a custom logging mechanism you need to implement your custom Logger and implement your custom Logger Repository. 

### Implementing the Logger class

When implementing HaSLI::Logger, you need to take care of three things: logging level changes, message logging and stream flushing. The default Logger destructor already handles the cleanup calls, logger name assignment, log message formatting as well as various `log(SeverityLevel, string)` decorations. Besides these methods, you can add anything else that you may desired, just remember, that these additions MUST be called by your custom Logger Repository Implementation, since LoggerManager only uses the methods defined in HaSLI::Logger interface. A good example of a specialized method, would be the SPD_Logger::addSink() method. This method is called only by SPD_LoggerRepository::registerSink() and not by LoggerManager. Bellow are some considerations you might want to look at before implementing your Custom Logger.

```cpp
void Logger::configure(SeverityLevel){
    /*
     * Manage Logging level changes per logger instance
     * 
     * You may want to make sure, that messages are not 
     * being logged when configuring the logging level, 
     * if your custom implementation does serial message
     * flushing (each logged message is flushed to stream
     * immediately) 
     */
}

void Logger::log(SeverityLevel, const std::string&){
    /*
     * Manage logging requests 
     *
     * Is your logging method thread-safe, or do you directly output
     * to a data-stream?
     */
}

void Logger::flush(){
    /*
     * Manage stream flushing
     * 
     * You may want to make sure that your flush implementation 
     * is thread-safe and has no data race conditions when multiple
     * logger flush simultaneously
     */
}
``` 

### Implementing the Logger Repository

When implementing your custom HaSLI::LoggerRepoInterface you need to consider thread-safety a lot more. This class will be responsible for creating and managing your loggers, so if it breaks, everything will break. Each method of LoggerRepoInterface will most likely not be called as often as HaSLI::Logger methods, so it's probably better to be a bit over zealous with edge case handling here than have your entire program crash. The most important part of this class will probably be the data container you use to store your HaSL::Logger implementations. You will need to consider, how easy it is to add, remove and search for elements. If you should allow duplicate elements, or only allow unique ones. How thread-safe addition/removal operations are and so on. Bellow are some considerations you might want to look at before implementing your Custom Logger Repository.

```cpp
LoggerPtr LoggerRepoInterface::registerLogger(const std::string&, 
                                              Logger::Deregistrator){
    /*
     * This is where you create your Custom Logger Implementations
     * and save them as weak_ptrs in your logger containers
     * 
     * Logger::Deregistrator functor is set by the LoggerManager, 
     * all you need to do is pass it to HaSLI::Logger constructor.
     * This functor binds to your Custom Logger Repository 
     * deregisterLogger(string) method.
     * 
     * Make sure to save your Custom Logger Implementations as
     * weak_ptr and NOT as shared_ptr in your containers. This 
     * way shared_ptr reference counter will not be incremented 
     * for the LoggerRepoInterface implementation and allow for 
     * automatic logger cleanup!
     * 
     * Also decide what you want to do when duplicate loggers are
     * registered to your repository
     * 
     * You should also consider simultaneous registerLogger() calls. 
     * Is your chosen LoggerPtr container thread-safe to expand? 
     * Does your chosen container support thread-safe deletion? 
     * 
     * In general we recommend to use an unordered_map with a mutex 
     * guarding logger registration/deregistration calls
     */
}

void LoggerRepoInterface::deregisterLogger(const std::string&){
    /*
     * This method will be called when HaSLI::Logger instances are
     * destroyed. You may want to do some resource cleanup if you 
     * use shared resources between your Logger Implementation
     * instances
     * 
     * You should also consider if handling logger specific resources
     * is needed. If so what happens, if logger was already cleaned-up?
     * 
     * Also, you need to make sure, that all exceptions that you can 
     * handle ARE handled here, since any unhandled exceptions will be 
     * suppressed by LoggerManager::deregisterLogger() method. This is
     * to ensure, that no exceptions are thrown during Logger destructor
     * execution.
     *
     * Finally, just like the registerLogger, this method can be called
     * simultaneously by different HaSLI::Logger instances. Do you need 
     * to ensure thread-safe access to this call?
     */
}

LoggerPtr LoggerRepoInterface::getLogger(const std::string&){
    /*
     * This method will let LoggerManager search and obtain specific 
     * HaSLI::Logger instances.
     * 
     * You should consider, what to do, when logger instance is not
     * found. What if you found it, but weak_ptr does not lock?
     */
}

LoggerMap LoggerRepoInterface::getLoggers(){
    /*
     * Return all of the managed HaSLI::Logger instances to the user
     * 
     * You will have to resolve type conversions between HaSLI::Logger
     * and your Custom Logger Implementation. Does your chosen Logger
     * container support this? Or will you need to iterate over it and
     * build the unordered_map from scratch?
     */
}

void LoggerRepoInterface::configure(const std::string&){
    /*
     * Configure message logging format (how it will look like once you
     * flush it). 
     * 
     * You might need to consider if thread-safety is needed once this 
     * method is called, however don't expect it be called often.
     */
}

void LoggerRepoInterface::configure(SeverityLevel){
    /*
     * Configure global logging level (which messages will be flushed, and
     * which ones will be ignored).
     * 
     * Same as the other configure method. Do you need thread-safety here?
     */
}
```

### Working with configuration files

You may want to allow for deserialization of your Custom Logger Repository Configuration into a JSON file. For this purpose, this library comes with [nlohmann_json](https://github.com/nlohmann/json) dependency. It is a comprehensive JSON file (de)serializer with an intuitive interface and good documentation.

## Modifying SPD Logging mechanism

This library comes with bare minimum, for what is needed to start logging. If you think a feature is missing. you can look up the [SPDLog](https://spdlog.docsforge.com/) documentation for implementation details and try implementing it. Contributions to the code base are always welcome, just remember to check the contribution guide!

## Testing your code

### Unit tests

Units test make sure than the functionality you develop behaves the way you are expecting it to. This library uses [gtest](https://github.com/google/googletest) as its unit testing framework. You may want to leverage it during your development.

### Integration tests

Integration tests make sure that the entire project is usable by external projects. Are all the symbols properly defined in your headers? Does dynamic type resolution work? Are the namespace member reachable? This library uses conan to both run integration tests and create packages for external projects. **conan/test_package/example.cpp** contains the main entry point for integration tests as well as the base SPD_LoggerRepository integration test. You can add your custom integration tests after the HaSLI::LoggerManager::terminate() call by setting your Custom Logger Repository via HaSLI::LoggerManager::initialise() method.

## Code sanitization

This project uses clang-format utiltiy as code formatter and clang-tidy as a linter. If you do not use an IDE with auto-formatting support, you can use the provided python utility to format your code by running `python3 utility/run-clang-format.py --dirs includes/ sources/ unit_tests/ --verbose --recursive`. 

This project also comes with specialized CMake module to run clang-tidy linter during code compilation. Please make sure that no warnings are left unresolved. 

You can also run memory analysis with valgrind, to make sure that no memory leaks occur. To do so, run the following ` python3 utility/run-valgrind.py build/sources/Example/EXAMPLE`.