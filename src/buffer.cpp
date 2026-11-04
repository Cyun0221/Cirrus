#include "cirrus/buffer.hpp"

namespace cirrus {

Buffer Buffer::allocate(Caps caps, std::size_t bytes) {
  Buffer b;
  b.caps = std::move(caps);
  b.data = std::make_shared<ByteBuffer>(bytes, 0);
  return b;
}

Buffer Buffer::make_eos() {
  Buffer b;
  b.eos = true;
  return b;
}

}  // namespace cirrus
