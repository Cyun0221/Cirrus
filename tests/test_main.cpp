// 极简测试：不引第三方框架，保证 clone 下来就能跑。
#include <cstdio>
#include <memory>
#include <string>

#include "cirrus/elements/console_sink.hpp"
#include "cirrus/elements/testpattern.hpp"
#include "cirrus/pipeline.hpp"

namespace {

int g_failed = 0;

void check(bool ok, const std::string& what) {
  if (ok) {
    std::printf("  ok   %s\n", what.c_str());
  } else {
    std::printf("  FAIL %s\n", what.c_str());
    ++g_failed;
  }
}

void test_caps() {
  using cirrus::Caps;
  const Caps a("video/x-raw", {{"format", "GRAY8"}, {"width", "160"}});
  const Caps b("video/x-raw", {{"format", "GRAY8"}, {"height", "120"}});
  const Caps c("video/x-raw", {{"format", "RGB"}});

  check(a.str() == "video/x-raw,format=GRAY8,width=160", "caps.str()");
  check(Caps::can_intersect(a, b), "same mime can intersect");
  check(!Caps::can_intersect(a, c), "different format cannot intersect");

  const Caps merged = Caps::intersect(a, b);
  check(merged.fields.size() == 3, "intersect merges fields");
  check(Caps::intersect(a, c).empty(), "intersect of mismatch is empty");
}

void test_buffer() {
  using cirrus::Buffer;
  using cirrus::Caps;
  auto buf = Buffer::allocate(Caps("video/x-raw", {{"format", "GRAY8"}}), 160 * 120);
  check(buf.size() == 160u * 120u, "buffer allocated with expected size");
  check(!buf.eos, "fresh buffer is not EOS");
  check(Buffer::make_eos().eos, "make_eos sets flag");
}

void test_pipeline() {
  using namespace cirrus;
  auto source = std::make_unique<TestPattern>("pattern", 64, 48, 25, 7);
  auto sink = std::make_unique<ConsoleSink>("out");
  ConsoleSink* sink_ptr = sink.get();

  Pipeline pipeline;
  pipeline.add(std::move(source)).add(std::move(sink));

  const int frames = pipeline.run();
  check(frames == 7, "pipeline pushes every produced frame");
  check(sink_ptr->count() == 7, "sink received every frame");

  const int limited = pipeline.run(3);
  check(limited == 0, "source exhausted after first run");
}

}  // namespace

int main() {
  std::printf("cirrus tests\n");
  test_caps();
  test_buffer();
  test_pipeline();

  if (g_failed == 0) {
    std::printf("\nall tests passed\n");
    return 0;
  }
  std::printf("\n%d test(s) failed\n", g_failed);
  return 1;
}
