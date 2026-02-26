#ifndef __HASLL_LOGGER_SINK_INTERFACE_HPP
#define __HASLL_LOGGER_SINK_INTERFACE_HPP

#include "HaSLL_Export.hpp"
#include "SeverityLevel.hpp"

#include <memory>
#include <stdexcept>
#include <string>

namespace HaSLL {
struct HASLL_EXPORT SinkInterface {
  virtual ~SinkInterface() = default;

  virtual void sink_it(const std::string&, SeverityLevel) = 0;

  virtual void flush_it() = 0;

  virtual std::string pattern() const = 0;
};

using SinkInterfacePtr = std::shared_ptr<SinkInterface>;
} // namespace HaSLL

#endif //__HASLL_LOGGER_SINK_INTERFACE_HPP