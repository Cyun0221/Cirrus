#include "cirrus/registry.hpp"

#include <utility>

#include "cirrus/elements/console_sink.hpp"
#include "cirrus/elements/testpattern.hpp"

namespace cirrus {

Registry& Registry::get() {
  static Registry instance;
  return instance;
}

Registry::Registry() {
  add({"testpattern", "source", "Synthetic grayscale gradient frames",
       {}, Caps("video/x-raw", {{"format", "GRAY8"}}),
       [] { return std::make_unique<TestPattern>(); }});

  add({"console", "sink", "Prints one line per frame", {}, {},
       [] { return std::make_unique<ConsoleSink>(); }});
}

void Registry::add(ElementInfo info) { entries_.push_back(std::move(info)); }

const ElementInfo* Registry::find(const std::string& name) const {
  for (const auto& e : entries_) {
    if (e.name == name) return &e;
  }
  return nullptr;
}

}  // namespace cirrus
