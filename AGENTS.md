# Repository Guidelines

## 项目结构与模块划分

Cirrus 是一个从轻量核心出发的现代 C++ 媒体框架。目前处于 M1 阶段，支持同步、线性管线；线程化、时钟调度和 caps 协商尚待实现。

项目定位与用途见 [项目愿景](docs/VISION.zh-CN.md)，文档语言政策见 [文档导航](docs/README.zh-CN.md)。具体架构、阶段计划与宪章条款仍待讨论；当前原型的取舍不代表长期限制。

- `include/cirrus/`：caps、buffer、element、pipeline 和 registry 的公共头文件。
- `src/`：框架核心实现。
- `elements/`：内置组件实现，对应头文件位于 `include/cirrus/elements/`。
- `tools/`：演示程序与 `cirrus-inspect` 查询工具。
- `tests/test_main.cpp`：不依赖第三方框架的测试程序。
- `docs/`：愿景、架构、设计讨论与贡献规范，入口见 [文档导航](docs/README.zh-CN.md)；修改行为时同步更新相关文档。
- `scripts/`：Windows 构建脚本。测试帧由代码生成，无需外部媒体素材。

## 构建、测试与本地运行

准备支持 C++20 的编译器，以及 CMake 3.16 或更新版本：

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
```

以上命令依次配置项目、构建全部目标并运行测试。执行 `./build/cirrus-demo` 查看五帧示例，执行 `./build/cirrus-inspect` 列出已注册组件。使用多配置生成器时，构建需加 `--config Release`，测试需加 `-C Release`，可执行文件通常位于 `build/Release/`。

Windows 未安装 CMake 时，确保 PATH 中有 `g++`，运行 `./scripts/build-local.ps1` 构建，再执行 `./build/cirrus-tests.exe` 测试。

## 代码风格与命名约定

遵循现有 C++ 风格：使用两空格缩进，左花括号与声明同行，头文件使用 `#pragma once`，代码放入 `cirrus` 命名空间。类型使用 `PascalCase`，函数和变量使用 `snake_case`，私有成员以下划线结尾。优先使用 RAII 和智能指针表达所有权；组件间传递 buffer 时保留像素内存共享语义。

仓库尚未配置格式化或静态检查工具。MSVC 启用 `/W4 /permissive-`，其他编译器启用 `-Wall -Wextra -Wpedantic`；提交时避免引入新的编译警告。

## 测试规范

在 `tests/test_main.cpp` 中添加职责明确的 `test_<behavior>()` 函数，使用现有 `check()` 辅助函数，并在 `main()` 中调用。覆盖正常行为及相关失败边界。目前没有强制覆盖率指标。CI 在 Ubuntu 上执行构建、CTest 和演示程序。

## 提交与 Pull Request 规范

新增提交使用 `type(scope): description`，范围可省略，描述使用简短的英文祈使句。主要类型包括 `feat`、`fix`、`chore` 和项目自定义的实验类型 `exp`；文档使用 `docs`，其他类型及示例见 [提交信息规范](docs/contributing/commits.zh-CN.md)。每次提交聚焦一个主题，无须重写历史提交。

PR 应说明行为变化、必要的设计取舍，以及验证命令和结果；有相关 issue 时附上链接。修改公共 API 或行为时，同步更新文档。用于 squash 合并的 PR 标题遵循相同的提交格式。

由 Codex 协助完成的提交，应在提交信息末尾空一行后添加以下共同作者署名，保留提交者为主要作者：

```text
Co-authored-by: Codex <noreply@openai.com>
```
