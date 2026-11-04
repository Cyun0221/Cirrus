#pragma once

#include <optional>
#include <string>
#include <utility>

#include "cirrus/buffer.hpp"

namespace cirrus {

/// element 的生命周期状态。
///
/// M1 只在 run() 前后整体切一次；M2 会做逐 element 的状态传播
/// （暂停要能把数据流截住，而不只是改个标记）。
enum class State { Null, Ready, Paused, Playing };

const char* state_name(State s);

/// 所有 element 的基类。
///
/// 三种角色靠 kind() 区分：source 产帧、filter 加工、sink 消费。
/// process() 是同步的：一帧走完整条链才回到管线，M2 用 queue element 切线程。
class Element {
 public:
  explicit Element(std::string name) : name_(std::move(name)) {}
  virtual ~Element() = default;

  Element(const Element&) = delete;
  Element& operator=(const Element&) = delete;

  const std::string& name() const { return name_; }

  virtual std::string kind() const = 0;

  /// 本 element 期望的输入 / 输出格式，供 M3 的协商使用。
  virtual Caps caps_in() const { return {}; }
  virtual Caps caps_out() const { return {}; }

  /// 处理一帧；返回 false 表示停止（EOS 或出错）。
  virtual bool process(Buffer&) { return true; }

  /// 仅 source 使用：产出一帧，没有更多数据时返回 nullopt。
  virtual std::optional<Buffer> pull() { return std::nullopt; }

  State state() const { return state_; }
  void set_state(State s) { state_ = s; }

 private:
  std::string name_;
  State state_ = State::Null;
};

/// 源：产帧。
class SourceElement : public Element {
 public:
  using Element::Element;
  std::string kind() const override { return "source"; }
  Caps caps_out() const override { return caps_; }

 protected:
  Caps caps_;
};

/// 过滤器：一进一出。
class FilterElement : public Element {
 public:
  using Element::Element;
  std::string kind() const override { return "filter"; }
};

/// 汇：消费帧，不再往下传。
class SinkElement : public Element {
 public:
  using Element::Element;
  std::string kind() const override { return "sink"; }
  Caps caps_in() const override { return caps_; }

 protected:
  Caps caps_;
};

}  // namespace cirrus
