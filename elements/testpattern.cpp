#include "cirrus/elements/testpattern.hpp"

#include <cstdint>

namespace cirrus {

TestPattern::TestPattern(std::string name, int width, int height, int fps, int total_frames)
    : SourceElement(std::move(name)),
      width_(width),
      height_(height),
      fps_(fps),
      total_frames_(total_frames) {
  caps_ = Caps("video/x-raw",
               {{"format", "GRAY8"},
                {"width", std::to_string(width_)},
                {"height", std::to_string(height_)},
                {"framerate", std::to_string(fps_) + "/1"}});
}

std::optional<Buffer> TestPattern::pull() {
  if (produced_ >= total_frames_) return std::nullopt;

  const std::size_t bytes = static_cast<std::size_t>(width_) * static_cast<std::size_t>(height_);
  Buffer buffer = Buffer::allocate(caps_, bytes);

  // 斜向渐变，帧与帧之间偏移，便于肉眼确认「画面在动」
  auto& data = *buffer.data;
  for (int y = 0; y < height_; ++y) {
    for (int x = 0; x < width_; ++x) {
      const int v = (x + y + produced_ * 7) & 0xFF;
      data[static_cast<std::size_t>(y) * static_cast<std::size_t>(width_) +
           static_cast<std::size_t>(x)] = static_cast<std::uint8_t>(v);
    }
  }

  buffer.pts_ns = static_cast<std::int64_t>(produced_) * 1'000'000'000LL / fps_;
  buffer.dts_ns = buffer.pts_ns;
  buffer.duration_ns = 1'000'000'000LL / fps_;

  ++produced_;
  return buffer;
}

}  // namespace cirrus
