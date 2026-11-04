#include "cirrus/element.hpp"

namespace cirrus {

const char* state_name(State s) {
  switch (s) {
    case State::Null: return "NULL";
    case State::Ready: return "READY";
    case State::Paused: return "PAUSED";
    case State::Playing: return "PLAYING";
  }
  return "UNKNOWN";
}

}  // namespace cirrus
