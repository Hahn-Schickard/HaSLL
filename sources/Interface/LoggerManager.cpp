#include "LoggerManager.hpp"

#include <algorithm>
#ifdef __GNUG__
#include <cxxabi.h>
#endif

using namespace HaSLL;
using namespace std;

RepoNotSet::RepoNotSet()
    : runtime_error("Logger Repository is not initialized.") {}

void LoggerManager::initialise(LoggerRepoPtr&& repo) {
  if (!repo_) {
    if (repo) {
      repo_ = move(repo);
    } else {
      throw invalid_argument("LoggerRepoPtr can not be nullptr");
    }
  } else {
    throw logic_error("Logger Repository is already initialized");
  }
}

void LoggerManager::terminate() {
  try {
    repo_.reset();
  } catch (...) { // NOLINT(bugprone-empty-catch)
    // do not let any error propagate out of the dtor
  }
}

LoggerPtr LoggerManager::registerLogger(const string& name) {
  if (!repo_) {
    throw RepoNotSet();
  }
  return repo_->registerLogger(name, &LoggerManager::deregisterLogger);
}

void LoggerManager::deregisterLogger(const string& name) {
  // @attention This method MUST never throw since it is used in Logger dtor
  if (repo_) {
    try {
      repo_->deregisterLogger(name);
    } catch (...) { // NOLINT(bugprone-empty-catch)
      // catch and surpress ALL throws
    }
  }
}

LoggerPtr LoggerManager::getLogger(const string& name) {
  if (!repo_) {
    throw RepoNotSet();
  }
  return repo_->getLogger(name);
}

LoggerManager::LoggerMap LoggerManager::getLoggers() {
  if (!repo_) {
    throw RepoNotSet();
  }
  return repo_->getLoggers();
}

void LoggerManager::configure(const string& logging_pattern) {
  if (!repo_) {
    throw RepoNotSet();
  }
  repo_->configure(logging_pattern);
}

void LoggerManager::configure(SeverityLevel level) {
  if (!repo_) {
    throw RepoNotSet();
  }
  repo_->configure(level);
}

void LoggerManager::configure(
    SeverityLevel level, const string& logging_pattern) {
  if (!repo_) {
    throw RepoNotSet();
  }
  repo_->configure(level, logging_pattern);
}

size_t LoggerManager::addSink(const SinkInterfacePtr& sink) {
  if (!sink) {
    throw invalid_argument("SinkInterfacePtr can not be empty");
  }
  if (!repo_) {
    throw RepoNotSet();
  }
  return repo_->addSink(sink);
}

void LoggerManager::removeSink(size_t id) {
  if (!repo_) {
    throw RepoNotSet();
  }
  repo_->removeSink(id);
}

const LoggerRepoInterface* LoggerManager::getRepo() {
  if (!repo_) {
    throw RepoNotSet();
  }
  return repo_.get();
}

string LoggerManager::demangle(const type_info& type) {
  string type_name = type.name();
#ifdef __GNUG__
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
#endif
  return type_name;
}

LoggerRepoPtr LoggerManager::repo_ = nullptr;