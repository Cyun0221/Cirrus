#include <cstdio>

#include "cirrus/registry.hpp"

int main() {
  using namespace cirrus;

  const auto& entries = Registry::get().all();
  std::printf("Cirrus elements (%zu)\n\n", entries.size());

  for (const auto& e : entries) {
    std::printf("  %-14s [%s]  %s\n", e.name.c_str(), e.kind.c_str(), e.description.c_str());
    if (!e.caps_in.empty()) std::printf("  %-14s   in : %s\n", "", e.caps_in.str().c_str());
    if (!e.caps_out.empty()) std::printf("  %-14s   out: %s\n", "", e.caps_out.str().c_str());
  }
  return 0;
}
