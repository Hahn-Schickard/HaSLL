#include "LoggerManager.hpp"

#include <algorithm>
#include <cxxabi.h>

using namespace HaSLI;
using namespace std;

void LoggerManager::initialise(LoggerRepoPtr repo) { repo_ = move(repo); }

void LoggerManager::terminate() { repo_.reset(); }

const static auto NO_REPO_SET_MSG = ". No logger repository initialized.";

LoggerPtr LoggerManager::registerLogger(const string& name) {
  if (repo_) {
    return repo_->registerLogger(name,
        [](const string& name) { LoggerManager::deregisterLogger(name); });
  } else {
    auto error_msg = "Could not register Logger " + name + NO_REPO_SET_MSG;
    throw runtime_error(error_msg);
  }
}

void LoggerManager::deregisterLogger(const string& name) {
  // @attention This method MUST never throw since it is used in Logger dtor
  if (repo_) {
    try {
      repo_->deregisterLogger(name);
    } catch (...) {
      // catch and surpress ALL throws
    }
  }
}

LoggerPtr LoggerManager::getLogger(const string& name) {
  if (repo_) {
    return repo_->getLogger(name);
  } else {
    auto error_msg = "Could not get Logger " + name + NO_REPO_SET_MSG;
    throw runtime_error(error_msg);
  }
}

LoggerManager::LoggerMap LoggerManager::getLoggers() {
  if (repo_) {
    return repo_->getLoggers();
  } else {
    auto error_msg = string("Could not get Loggers ") + NO_REPO_SET_MSG;
    throw runtime_error(error_msg);
  }
}

void LoggerManager::configurePattern(const string& logging_pattern) {
  if (repo_) {
    repo_->configurePattern(logging_pattern);
  } else {
    auto error_msg =
        string("Could not configure logging pattern ") + NO_REPO_SET_MSG;
    throw runtime_error(error_msg);
  }
}

void LoggerManager::configureLevel(SeverityLevel level) {
  if (repo_) {
    repo_->configureLevel(level);
  } else {
    auto error_msg =
        string("Could not configure logging level ") + NO_REPO_SET_MSG;
    throw runtime_error(error_msg);
  }
}

LoggerRepoPtr LoggerManager::getRepo() { return repo_; }

string LoggerManager::demangle(const type_info& type) {
  string type_name = type.name();
  int status;
  char* demangled_name =
      abi::__cxa_demangle(type_name.c_str(), nullptr, nullptr, &status);
  if (status == 0) {
    type_name = demangled_name;
    free(demangled_name);
    type_name.erase(
        remove(type_name.begin(), type_name.end(), '*'), type_name.end());
  } else if (status == -1) {
    throw bad_alloc();
  } else if (status == -2) {
    throw logic_error("Mangled name does not follow C++ ABI mangling rules");
  } else if (status == -3) {
    throw invalid_argument(
        "One of the arguments of __cxa_demangle function call is invalid.");
  } else {
    throw logic_error(
        "__cxa_demangle returned an unknown error code: " + to_string(status));
  }
  return type_name;
}

LoggerRepoPtr LoggerManager::repo_ = nullptr;