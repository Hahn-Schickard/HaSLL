#ifndef __LOGGER_SINK_INTERFACE_HPP
#define __LOGGER_SINK_INTERFACE_HPP

namespace HaSLI {
struct SinkInterface {
  SinkInterface() = default;
  SinkInterface(const SinkInterface&) = default;
  SinkInterface(SinkInterface&&) = default;

  virtual ~SinkInterface() = default;
};

using SinkInterfacePtr = std::unique_ptr<SinkInterface>;
} // namespace HaSLI

#endif //__LOGGER_SINK_INTERFACE_HPP