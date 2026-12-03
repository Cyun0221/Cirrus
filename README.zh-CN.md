# Cirrus

[English](README.md) | **简体中文**

一个低成本接入、以模块化构建帧处理链路的现代 C++ 媒体框架。

> **状态：M1** —— 线性管线已跑通（`testpattern → console`）。
> 线程化、caps 协商、编解码都在路线图里。

## 为什么做这个

Cirrus 从零设计，采用 C++20，通过统一的公开接口和可选择的模块，让应用快速
打通媒体帧传递与处理链路，降低接入、构建、配置和运行成本。应用尽量只承担
所选能力的依赖与成本。

长期目标是逐步覆盖 GStreamer 的大部分常用能力，并拓展现有方案未充分满足的场景。

当前 M1 原型是迈向这一目标的第一个可运行增量。
[项目愿景](docs/VISION.zh-CN.md) 说明项目定位与实际用途；文档语言政策见
[文档导航](docs/README.zh-CN.md)。

## 关于名字

*Cirrus*（读作 /ˈsɪr.əs/）是**卷云**——高空那种丝缕状的薄云，由冰晶组成，
是天空里看起来最轻的一种云。

这个名字同时装了三件事：

- **云**：cirrus 本身就是云的一种形态。
- **C**：和 ID *Cyun* 同一个首字母。
- **轻**：卷云是天上最薄的云，这也是这个框架想成为的样子——
  一层薄薄的东西，而不是一套沉重的栈。

## 构建

需要一个支持 C++20 的编译器。

**CMake（推荐）**

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
```

**Windows 且没有 CMake**（用 PATH 里的 `g++`）

```powershell
.\scripts\build-local.ps1
```

## 运行

```bash
./build/cirrus-demo      # testpattern -> console，5 帧
./build/cirrus-tests     # 单元测试
./build/cirrus-inspect   # 列出所有 element 和它们的 caps
```

`cirrus-demo` 的输出：

```
[bus] pipeline: PLAYING
frame   1  pts=   0.0 ms  bytes=19200  caps=video/x-raw,format=GRAY8,height=120,width=160,framerate=30/1
...
[bus] pipeline: EOS after 5 frames
```

## 结构

```
include/cirrus/
  caps.hpp       格式描述 + 求交集
  buffer.hpp     一帧数据，像素内存共享
  element.hpp    基类，三种角色：source / filter / sink
  pipeline.hpp   线性链，驱动"拉取—处理"循环
  registry.hpp   element 查表（cirrus-inspect 用）

elements/
  testpattern    合成源，不依赖任何外部素材
  console_sink   调试汇

tools/
  demo           最小的端到端示例
  cirrus-inspect 列出已注册的 element
```

项目愿景、设计与贡献指南见[文档导航](docs/README.zh-CN.md)。
[M1 设计说明](docs/architecture/m1-design.zh-CN.md)记录原型的设计取舍。

## 路线图

| 阶段 | 内容 |
|---|---|
| **M1** ✅ | caps / buffer / element / pipeline，线性链路 |
| M2 | 线程化（`queue`）、时钟、按 PTS 输出、逐 element 状态 |
| M3 | caps 协商（`fixate`）、`convert`、FFmpeg 解码 element |
| M4 | `tee` 分支、EOS/seek、`cirrus-inspect`、文档补全 |

## 许可

MIT
