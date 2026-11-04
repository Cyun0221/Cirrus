#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include "cirrus/caps.hpp"

namespace cirrus {

using ByteBuffer = std::vector<std::uint8_t>;

/// 一帧数据。
///
/// 关键决策：data 用 shared_ptr 共享，element 之间只传句柄，不拷贝像素。
/// M2 引入线程后，这层共享让「一个 buffer 被多个下游读」是安全的——
/// 引用计数归零才释放。
struct Buffer {
  Caps caps;
  std::shared_ptr<ByteBuffer> data;
  std::int64_t pts_ns = 0;       // 显示时间戳
  std::int64_t dts_ns = 0;       // 解码时间戳
  std::int64_t duration_ns = 0;  // 本帧时长
  bool eos = false;              // 流结束标记

  std::size_t size() const { return data ? data->size() : 0; }

  static Buffer allocate(Caps caps, std::size_t bytes);
  static Buffer make_eos();
};

}  // namespace cirrus
