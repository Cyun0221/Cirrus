#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "cirrus/element.hpp"

namespace cirrus {

using MessageFn = std::function<void(const std::string&)>;

/// 线性管线：第一个 element 必须是 source，其余按顺序串起来。
///
/// M1 刻意不做图（graph）：先证明「一帧能完整走完一条链」，
/// 分支（tee）和线程化（queue）留给 M2/M4。
class Pipeline {
 public:
  Pipeline() = default;
  Pipeline(const Pipeline&) = delete;
  Pipeline& operator=(const Pipeline&) = delete;

  Pipeline& add(std::unique_ptr<Element> element);

  /// 同步跑一遍。max_frames <= 0 表示直到 source 耗尽。
  /// 返回值是实际推送的帧数。
  int run(int max_frames = 0);

  void on_message(MessageFn fn) { on_message_ = std::move(fn); }

  const std::vector<std::unique_ptr<Element>>& elements() const { return elements_; }

 private:
  void emit(const std::string& text);

  std::vector<std::unique_ptr<Element>> elements_;
  MessageFn on_message_;
};

}  // namespace cirrus
