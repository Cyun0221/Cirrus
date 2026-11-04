#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "cirrus/caps.hpp"
#include "cirrus/element.hpp"

namespace cirrus {

struct ElementInfo {
  std::string name;
  std::string kind;
  std::string description;
  Caps caps_in;
  Caps caps_out;
  std::function<std::unique_ptr<Element>()> create;
};

/// element 注册表。
///
/// 存在的意义是让 cirrus-inspect 能在不链接具体 element 的情况下
/// 列出所有能力——和 gst-inspect-1.0 的用途一样。
class Registry {
 public:
  static Registry& get();

  void add(ElementInfo info);
  const std::vector<ElementInfo>& all() const { return entries_; }
  const ElementInfo* find(const std::string& name) const;

 private:
  Registry();
  std::vector<ElementInfo> entries_;
};

}  // namespace cirrus
