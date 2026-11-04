#pragma once

#include <string>

#include "cirrus/element.hpp"

namespace cirrus {

/// 调试汇：每帧打印一行，用于确认管线跑通。
class ConsoleSink : public SinkElement {
 public:
  explicit ConsoleSink(std::string name = "console");

  bool process(Buffer& buffer) override;

  int count() const { return count_; }

 private:
  int count_ = 0;
};

}  // namespace cirrus
