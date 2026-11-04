#include <cstdio>
#include <memory>

#include "cirrus/elements/console_sink.hpp"
#include "cirrus/elements/testpattern.hpp"
#include "cirrus/pipeline.hpp"

int main() {
  using namespace cirrus;

  auto source = std::make_unique<TestPattern>("pattern", 160, 120, 30, 5);
  auto sink = std::make_unique<ConsoleSink>("out");
  ConsoleSink* sink_ptr = sink.get();

  Pipeline pipeline;
  pipeline.on_message([](const std::string& m) { std::printf("[bus] %s\n", m.c_str()); });
  pipeline.add(std::move(source)).add(std::move(sink));

  const int frames = pipeline.run();
  std::printf("\n%d frames pushed, %d received\n", frames, sink_ptr->count());
  return frames == 5 ? 0 : 1;
}
