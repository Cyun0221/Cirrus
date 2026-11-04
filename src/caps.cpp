#include "cirrus/caps.hpp"

#include <sstream>

namespace cirrus {

std::string Caps::str() const {
  if (empty()) return "ANY";
  std::ostringstream os;
  os << mime;
  for (const auto& [k, v] : fields) os << ',' << k << '=' << v;
  return os.str();
}

bool Caps::can_intersect(const Caps& a, const Caps& b) {
  if (a.empty() || b.empty()) return true;
  if (a.mime != b.mime) return false;
  for (const auto& [k, v] : a.fields) {
    auto it = b.fields.find(k);
    if (it != b.fields.end() && it->second != v) return false;
  }
  return true;
}

Caps Caps::intersect(const Caps& a, const Caps& b) {
  if (a.empty()) return b;
  if (b.empty()) return a;
  if (a.mime != b.mime) return {};
  Caps out = a;
  for (const auto& [k, v] : b.fields) {
    auto it = out.fields.find(k);
    if (it == out.fields.end()) {
      out.fields.emplace(k, v);
    } else if (it->second != v) {
      return {};
    }
  }
  return out;
}

}  // namespace cirrus
