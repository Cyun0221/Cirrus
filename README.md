# Cirrus

**English** | [简体中文](README.zh-CN.md)

A modern C++ media framework for low-cost integration and modular frame pipelines.

> **Status: M1** — linear pipeline works (`testpattern → console`).
> Threads, caps negotiation and codecs are on the roadmap.

## Why

Cirrus is designed from the ground up in C++20. Consistent public interfaces and
optional modules help applications get media frames flowing quickly, with low
adoption, build, configuration, and runtime costs. Applications should, as far as
practical, bear only the dependencies and costs of their selected capabilities.

Its long-term goal is to cover most commonly used GStreamer capabilities and
address scenarios that existing approaches do not adequately serve.

The current M1 prototype is the first working increment toward that goal.
See the [project vision](docs/VISION.md) for positioning and practical purpose,
and the [documentation index](docs/README.md) for the language policy.

## About the name

*Cirrus* (pronounced /ˈsɪr.əs/) is **cirrus cloud** — the thin, wispy ice-crystal cloud
high in the sky, the lightest-looking cloud there is.

The name carries three things at once:

- **Cloud** — cirrus is one of the shapes a cloud takes.
- **C** — the same initial as the handle *Cyun*.
- **Light** — cirrus is the thinnest cloud up there, which is what this framework wants to be:
  a thin, readable layer instead of a heavy stack.

## Build

Requires a C++20 compiler. CMake 3.16 or newer is recommended.

**CMake (recommended)**

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
```

With a multi-configuration generator, build with `--config Release` and run
CTest with `-C Release`. Generated executables are usually under
`build/Release/`.

**Windows without CMake** (uses `g++` from PATH)

```powershell
.\scripts\build-local.ps1
.\build\cirrus-tests.exe
```

## Run

```bash
./build/cirrus-demo      # testpattern -> console, 5 frames
./build/cirrus-tests     # unit tests
./build/cirrus-inspect   # list elements and their caps
```

`cirrus-demo` output:

```
[bus] pipeline: PLAYING
frame   1  pts=   0.0 ms  bytes=19200  caps=video/x-raw,format=GRAY8,framerate=30/1,height=120,width=160
...
[bus] pipeline: EOS after 5 frames
```

## Current scope

M1 is a synchronous, linear-pipeline prototype:

- Buffers share their pixel memory through `std::shared_ptr`.
- Elements have source, filter, or sink roles.
- Caps use a minimal `mime + string fields` model without ranges or fixation.
- One source is pulled at a time; threads, queues, clocks, error propagation,
  branching, seeking, and codec integration are not implemented yet.

The prototype is intended to establish a small working baseline, not to claim
production readiness or feature parity with mature media frameworks. See the
[media pipeline discussion](docs/discussions/2026-12-03-media-pipeline.zh-CN.md)
for the capabilities currently being explored.

## Repository layout

```
include/cirrus/
  caps.hpp       format description + intersect
  buffer.hpp     one frame, shared pixel memory
  element.hpp    base class, roles: source / filter / sink
  pipeline.hpp   linear chain, drives the pull-process loop
  registry.hpp   element lookup (used by cirrus-inspect)

elements/
  testpattern    synthetic source, no external assets
  console_sink   debug sink

tools/
  demo           the smallest end-to-end example
  cirrus-inspect lists registered elements

src/             framework implementation
tests/           dependency-free test program
docs/            vision, architecture, discussions, and contribution guides
```

See the [documentation index](docs/README.md) for the project vision, design,
and contribution guides. The [M1 design notes](docs/architecture/m1-design.md)
explain the prototype's decisions and tradeoffs.

## Roadmap

The following M1–M4 outline is preliminary and may change after validating a
real media pipeline use case.

| Milestone | Content |
|---|---|
| **M1** ✅ | caps / buffer / element / pipeline, linear chain |
| M2 | threads (`queue`), clock, PTS pacing, per-element state |
| M3 | caps negotiation (`fixate`), `convert`, FFmpeg decode element |
| M4 | `tee` branches, EOS/seek, `cirrus-inspect`, docs polish |

## License

MIT
