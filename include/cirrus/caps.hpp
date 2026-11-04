#pragma once

#include <map>
#include <string>

namespace cirrus {

/// 媒体格式描述。
///
/// M1 用「mime + 字段」的最简模型：字段值都是字符串，不做取值范围。
/// 真正的协商（intersect / fixate）在 M3 展开，这里只保留接口形状。
struct Caps {
  std::string mime;                           // 例：video/x-raw
  std::map<std::string, std::string> fields;  // width / height / format / framerate

  Caps() = default;
  Caps(std::string m, std::map<std::string, std::string> f)
      : mime(std::move(m)), fields(std::move(f)) {}

  bool empty() const { return mime.empty(); }

  /// 形如 video/x-raw,format=GRAY8,width=160,height=120
  std::string str() const;

  /// 两个 caps 是否可能匹配：mime 相同，且同名字段取值一致。
  static bool can_intersect(const Caps& a, const Caps& b);

  /// 取交集；不可匹配时返回空 Caps。
  static Caps intersect(const Caps& a, const Caps& b);

  bool operator==(const Caps& o) const { return mime == o.mime && fields == o.fields; }
  bool operator!=(const Caps& o) const { return !(*this == o); }
};

}  // namespace cirrus
