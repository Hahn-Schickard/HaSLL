#ifndef __HASLL_LOGGER_SINK_INTERFACE_HPP
#define __HASLL_LOGGER_SINK_INTERFACE_HPP

#include "SeverityLevel.hpp"

#include <stdexcept>
#include <string>

namespace HaSLL {
struct SinkInterface {
  SinkInterface() = default;

  explicit SinkInterface(const std::string& pattern) : pattern_(pattern) {}

  SinkInterface(const SinkInterface&) = default;

  SinkInterface(SinkInterface&&) = default;

  virtual ~SinkInterface() = default;

  virtual void sink_it(const std::string&, SeverityLevel) {
    throw std::runtime_error(
        "Called base implementation for SinkInterface::sink_it");
  }

  virtual void flush_it() {
    throw std::runtime_error(
        "Called base implementation for SinkInterface::flush_it");
  }

  std::string pattern() const { return pattern_; }

private:
  std::string pattern_;
};

using SinkInterfacePtr = std::unique_ptr<SinkInterface>;
} // namespace HaSLL

#endif //__HASLL_LOGGER_SINK_INTERFACE_HPP