# Design

**English** | [简体中文](m1-design.zh-CN.md)

This document records M1 design choices and preliminary milestone directions.
The [project vision](../VISION.md) records the agreed long-term direction. The
non-goals and interface-preservation assumptions below describe the prototype's
scope and may be revisited as the architecture evolves.

This document records **why the code looks like this**, which matters more than the code itself.

The goal: someone working on C++ audio/video should be able to understand the whole
structure and its trade-offs in half an hour.

---

## 1. Why a linear pipeline before a graph

GStreamer's core is a graph (pad links, nested bins, dynamic pads). The complexity there is:

- pad activation and negotiation order
- buffer copying when branching (tee's reference counting)
- cycles and state propagation

Starting with a graph usually ends in "structure is impressive, nothing runs". M1 picks a straight line:

```
source → filter → ... → sink
```

`Pipeline::run()` is one loop: pull a frame from the source, hand it downstream, stop when there is none.

**Cost**: M1 can only express a linear chain — no mixing, no branching.
**Benefit**: `./cirrus-demo` prints output on day one, and every later layer of complexity
has a real baseline to compare against.

---

## 2. Why `shared_ptr<vector<uint8_t>>` for buffers

Three options:

| Option | Problem |
|---|---|
| Copy a `vector` per frame | 1080p RGB is ~6 MB per frame; one copy per element is a disaster |
| Raw pointer + hand-written refcount | Zero-copy, but leaks are easy and much harder to debug once threads arrive |
| `shared_ptr` | Zero-copy + automatic release, at the cost of one atomic op |

We take the third. Passing a buffer hands over a 16-byte handle; the pixel data exists once.

When M2 adds threads, this semantics directly supports `tee`: several downstream elements
hold the same `shared_ptr`, and the memory is freed when the last reader drops it.

---

## 3. Why caps are "string fields" for now

A real caps system is an algebra: ranges (`width=[160,1920]`), sets, nested structures,
fixate rules…

M1 only does `mime + map<string,string>`, and `intersect` only requires equal fields.

**Reason**: the hard part of negotiation is *when* it happens and *what to do on failure*,
not field parsing. The simplest model lets us put the call sites in place (source's output caps,
sink's input caps); M3 can swap the implementation without touching callers.

**Known limitation**: `width=160` and `width=1920` cannot express a range — only enumeration.

---

## 4. Why only four states

`NULL → READY → PAUSED → PLAYING`, same as GStreamer.

But in M1 the states are just a flag:

- everything is set to PLAYING before `run()`
- everything goes back to NULL after

**Real propagation waits for M2**: PAUSED must mean "data flow stops but allocated resources stay",
which requires each element to block at some point — i.e. threads and condition variables.

The enum exists now so that M2 changes implementations, not interfaces.

---

## 5. Why a Registry

Without it, `cirrus-inspect` would hard-code the element list, and adding an element means
editing two places.

The registry centralises "name → constructor / description / caps"; the tool just iterates it.
Same purpose as `gst-inspect-1.0`: **see capabilities without running a pipeline**.

M4 could switch to self-registration via macros or static initialisers; M1 registers explicitly
to avoid static initialisation order problems.

---

## 6. Non-goals

| Not doing | Why |
|---|---|
| Full media format support | FFmpeg already does it; M3 adds exactly one decode element |
| Stable plugin ABI | Personal project — readability first |
| Graphical pipeline editor | Tooling is not the hard problem |
| Platform abstraction layer per OS | Standard C++ is enough; specialise only where performance demands |

---

## 7. Direction for M2

In dependency order:

1. **`queue` element** — bounded queue + worker thread, becomes the thread boundary
2. **`Clock`** — monotonic clock + base time; sinks wait according to PTS
3. **State propagation** — workers block in PAUSED, wake in PLAYING
4. **Back-pressure** — when the queue is full, block upstream instead of dropping or growing forever

After these four, `testpattern → queue → console` will output at a real 30 fps pace
instead of finishing instantly — that is the line between a *framework* and a *toy*.
