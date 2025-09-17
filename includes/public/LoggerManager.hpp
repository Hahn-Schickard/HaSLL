/**
 * @file LoggerManager.hpp
 * @author Dovydas Girdvainis (dovydas.girdvainis@hahn-schickard.de)
 * @version 0.1
 * @date 2022-09-01
 *
 * @copyright Copyright (c) 2022
 *
 */

#ifndef __HASLL_LOGGER_MANAGER_HPP
#define __HASLL_LOGGER_MANAGER_HPP

#include "LoggerRepoInterface.hpp"

#include <memory>
#include <stdexcept>
#include <unordered_map>

namespace HaSLL {

/**
 * @brief %Logger Repository Interface Not Set exception.
 * Thrown by %Logger Manager when it has no valid logger repository interface
 * implementation set
 *
 */
struct RepoNotSet : std::runtime_error {
  RepoNotSet();
  explicit RepoNotSet(const std::string& message);
};

/**
 * @brief Global %Logger Manager. This class is used as a primary interface to
 * obtain and manage Loggers.
 *
 * For this class to be functional, a valid LoggerRepoInterface implementation
 * must be provided via void initialise(LoggerRepoPtr) method, BEFORE any
 * loggers are registered.
 *
 */
struct LoggerManager {
  using LoggerMap = LoggerRepoInterface::LoggerMap;

  /**
   * @brief Initialises the LoggerManager with a given repo implementation
   *
   * @attention This method MUST be called before any other method is used. It
   * is generally advised to call this method in your main entry function,
   * before any loggers are registered. Once this is done, further calls to set
   * LoggerRepoPtr will result in a std::logic_error exception being thrown.
   *
   * @throws std::logic_error if Logger Repository is already set
   * @throws std::invalid_argument if a given value is nullptr
   *
   * @param repo
   */
  static void initialise(LoggerRepoPtr&& repo);

  /**
   * @brief Destroys the internal logger repository and any owned logger
   * implementations.
   *
   * All existing HasLL::LoggerPtr instances will still be valid, but will no
   * longer log any messages AND will throw std::runtime_error on new calls.
   * No new HasLL::LoggerPtr will be created with registerLogger() calls and
   * all new calls will throw RepoNotSet exception.
   */
  static void terminate();

  ///@cond
  LoggerManager(const LoggerManager&) = delete;
  LoggerManager(LoggerManager&&) = delete;
  LoggerManager& operator=(const LoggerManager&) = delete;
  LoggerManager& operator=(LoggerManager&&) = delete;
  ///@endcond

  /**
   * @brief Registers a new logger with a given name to the logger repository
   *
   * If the requested Logger already exists, returns that instance
   *
   * @throws std::runtime_error if base implementation is called
   * @throws RepoNotSet if no logger repository has been set
   *
   * @return LoggerPtr
   */
  static LoggerPtr registerLogger(const std::string&);

  /**
   * @brief Registers a new logger to the logger repository by using it's type
   * as a name
   *
   * If the requested Logger already exists, returns that instance
   *
   * @throws std::runtime_error if base implementation is called
   * @throws RepoNotSet if no logger repository has been set
   *
   * @tparam T
   * @return LoggerPtr
   */
  template <typename T> static LoggerPtr registerTypedLogger(T name) {
    return registerLogger(getTypeName(name));
  }

  /**
   * @brief Tries to remove a logger by a given name.
   *
   * @throws std::runtime_error if base implementation is called
   * @throws std::out_of_range if given logger name was not found
   * @throws RepoNotSet if no logger repository has been set
   */
  static void deregisterLogger(const std::string&);

  /**
   * @brief Tries to find a logger with a given name.
   *
   * @throws std::out_of_range if given logger name was not found
   * @throws std::logic_error if internally managed weak_ptr has expired
   * @throws RepoNotSet if no logger repository has been set
   *
   * @return LoggerPtr
   */
  static LoggerPtr getLogger(const std::string&);

  /**
   * @brief Get all of the managed loggers
   *
   * @throws std::runtime_error if base implementation is called
   * @throws RepoNotSet if no logger repository has been set
   *
   * @return LoggerMap
   */
  static LoggerMap getLoggers();

  /**
   * @brief Changes the global logging pattern
   *
   * @throws RepoNotSet if no logger repository has been set
   *
   * @param logging_pattern
   */
  static void configure(const std::string& logging_pattern);

  /**
   * @brief Changes the global logging pattern for all managed loggers
   *
   * @throws RepoNotSet if no logger repository has been set
   *
   * @param level
   */
  static void configure(SeverityLevel level);

  /**
   * @brief Configure both global logging level and log message format at the
   * same time
   *
   * @param level
   * @param logging_pattern
   */
  static void configure(
      SeverityLevel level, const std::string& logging_pattern);

  /**
   * @brief Add a new output sink to the internal logger repository
   *
   * @throws RepoNotSet if no logger repository has been set
   *
   * @param sink
   * @return size_t - id of the added sink, used to remove it
   */
  static size_t addSink(const SinkInterfacePtr& sink);

  /**
   * @brief Searches for a given sink and removes it from logger repository if
   * it exists
   *
   * @throws RepoNotSet if no logger repository has been set
   *
   * @param id
   */
  static void removeSink(size_t id);

  /**
   * @brief Get the hosted LoggerRepoInterface implementation
   *
   * Use dynamic_cast<const IMPLEMENTATION_TYPE*>(const LoggerRepoInterface)
   * to resolve the implementation
   *
   * @throws RepoNotSet if no logger repository has been set
   *
   * @return const LoggerRepoInterface*
   */
  static const LoggerRepoInterface* getRepo();

private:
  LoggerManager() = default;
  ~LoggerManager() = default;

  template <typename T> static std::string getTypeName(const T& type) {
    return demangle(typeid(type));
  }

  static std::string demangle(const std::type_info& type);

  static LoggerRepoPtr repo_;
};
} // namespace HaSLL

#endif //__HASLL_LOGGER_MANAGER_HPP