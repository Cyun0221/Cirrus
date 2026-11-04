#include "cirrus/pipeline.hpp"

#include <utility>

namespace cirrus {

Pipeline& Pipeline::add(std::unique_ptr<Element> element) {
  if (element) elements_.push_back(std::move(element));
  return *this;
}

void Pipeline::emit(const std::string& text) {
  if (on_message_) on_message_(text);
}

int Pipeline::run(int max_frames) {
  if (elements_.empty()) {
    emit("error: pipeline is empty");
    return 0;
  }

  auto* source = dynamic_cast<SourceElement*>(elements_.front().get());
  if (source == nullptr) {
    emit("error: first element must be a source");
    return 0;
  }

  for (auto& e : elements_) e->set_state(State::Playing);
  emit("pipeline: PLAYING");

  int frames = 0;
  while (max_frames <= 0 || frames < max_frames) {
    auto maybe = source->pull();
    if (!maybe) break;

    Buffer buffer = std::move(*maybe);
    if (buffer.eos) break;

    bool keep_going = true;
    for (std::size_t i = 1; i < elements_.size(); ++i) {
      if (!elements_[i]->process(buffer)) {
        keep_going = false;
        break;
      }
    }

    ++frames;
    if (!keep_going) break;
  }

  for (auto& e : elements_) e->set_state(State::Null);
  emit("pipeline: EOS after " + std::to_string(frames) + " frames");
  return frames;
}

}  // namespace cirrus
