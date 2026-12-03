# Cirrus 文档导航

[English](README.md) | **简体中文**

从[项目愿景](VISION.zh-CN.md)了解 Cirrus 的定位与用途，再按需要阅读以下文档。

## 内容划分

| 位置 | 回答的问题 | 内容职责 |
|---|---|---|
| [VISION.md](VISION.zh-CN.md) | Cirrus 是什么，用来做什么？ | 项目定位与实际用途 |
| [constitution/](constitution/README.zh-CN.md) | 长期坚持什么？ | 项目原则、取舍与修订规则 |
| [architecture/](architecture/README.zh-CN.md) | 现在怎样工作？ | 当前结构、契约与关键机制 |
| [decisions/](decisions/README.zh-CN.md) | 为什么这样选择？ | 重要架构决策及其理由（ADR） |
| [discussions/](discussions/README.md) | 有哪些思考与开放问题？ | 随想、场景探索与讨论记录，可使用中文 |
| [proposals/](proposals/README.zh-CN.md) | 哪些变化正在讨论？ | 设计提案、备选方案与讨论点（RFC） |
| [roadmap/](roadmap/README.zh-CN.md) | 下一步做什么？ | 优先级、阶段目标与验收标准 |
| [guides/](guides/README.zh-CN.md) | 怎样使用？ | 入门、集成、扩展与调试 |
| [contributing/](contributing/README.zh-CN.md) | 怎样参与？ | 开发流程与贡献规范 |

仓库根目录的 README 负责项目介绍和可运行命令；`AGENTS.md` 为编码助手提供
简短指引，并引用共用文档。

## 已有文档

- [M1 设计说明](architecture/m1-design.zh-CN.md)：原型取舍与初步演进方向。
- [提交信息规范](contributing/commits.zh-CN.md)：提交类型、信息格式与署名。

## 语言与文件放置

英文对外优先，中文正式支持。正式文档保持双语；讨论与设计草稿允许从任一语言
开始。译文未同步时须明确说明。

同一主题的语言版本放在一起：`topic.md` 与 `topic.zh-CN.md`。每个目录使用
`README.md` 和 `README.zh-CN.md` 作为入口。主题文件使用含义明确的小写英文名，
单词用连字符连接。需要图片等配套资源时，在文档附近创建 `assets/` 子目录。

架构说明描述已实现行为，提案描述候选变化，路线图描述未来意图，三者应明确区分。
更细的目录、模板、编号与评审流程留待讨论确认。
