#include "cirrus/elements/console_sink.hpp"

#include <cstdio>

namespace cirrus {

ConsoleSink::ConsoleSink(std::string name) : SinkElement(std::move(name)) {}

bool ConsoleSink::process(Buffer& buffer) {
  ++count_;
  std::printf("frame %3d  pts=%6.1f ms  bytes=%zu  caps=%s\n", count_,
              static_cast<double>(buffer.pts_ns) / 1e6, buffer.size(),
              buffer.caps.str().c_str());
  return true;
}

}  // namespace cirrus
