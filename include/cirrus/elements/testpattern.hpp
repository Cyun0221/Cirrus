#pragma once

#include <string>

#include "cirrus/element.hpp"

namespace cirrus {

/// 合成源：生成灰度高渐变帧，不依赖任何外部文件。
///
/// 用途是「没有素材也能跑通管线」——CI 和新人第一次 clone 都能直接看到输出。
class TestPattern : public SourceElement {
 public:
  explicit TestPattern(std::string name = "testpattern", int width = 160, int height = 120,
                       int fps = 30, int total_frames = 30);

  std::optional<Buffer> pull() override;

  int width() const { return width_; }
  int height() const { return height_; }
  int fps() const { return fps_; }

 private:
  int width_;
  int height_;
  int fps_;
  int total_frames_;
  int produced_ = 0;
};

}  // namespace cirrus
