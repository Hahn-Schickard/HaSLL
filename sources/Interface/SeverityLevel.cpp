#include "SeverityLevel.hpp"

using namespace std;

namespace HaSLI {
string toString(SeverityLevel level) {
  switch (level) {
  case SeverityLevel::Trace: {
    return "trace";
  }
  case SeverityLevel::Debug: {
    return "debug";
  }
  case SeverityLevel::Info: {
    return "info";
  }
  case SeverityLevel::Warning: {
    return "warning";
  }
  case SeverityLevel::Error: {
    return "error";
  }
  case SeverityLevel::Critical: {
    return "critical";
  }
  case SeverityLevel::Off:
  default: {
    return "off";
  }
  }
}
} // namespace HaSLI