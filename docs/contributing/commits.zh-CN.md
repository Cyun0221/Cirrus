# 提交信息规范

[English](commits.md) | **简体中文**

## 格式

新增提交及用于 squash 合并的 PR 标题统一采用：

```text
type(scope): description
```

类型必填且使用小写，范围可省略。描述使用简短的英文祈使句，末尾不加句号。
范围填写受影响的模块，如 `buffer`、`pipeline`、`caps` 或 `docs`。
每次提交聚焦一个完整主题，无须重写历史提交。

## 类型

| 类型 | 使用场景 |
|---|---|
| `feat` | 新增可用能力或扩展已有行为 |
| `fix` | 修复错误行为 |
| `chore` | 仓库维护与开发辅助工具 |
| `exp` | 实验实现或方案探索，为本项目自定义类型 |
| `docs` | 仅修改文档 |
| `test` | 增补或调整测试，不改变生产代码行为 |
| `refactor` | 调整代码结构，不改变可观察行为 |
| `perf` | 保持行为的性能优化 |
| `build` | 构建系统、编译选项或依赖变更 |
| `ci` | CI 工作流与自动化 |
| `style` | 仅调整代码格式 |
| `revert` | 撤销已有变更，正文注明被撤销的提交 |

按变更的主要目的选择类型。修复及其回归测试使用 `fix`；新功能及其配套文档
可以放在同一个 `feat` 提交中。

## 示例与实验提交

```text
feat(pipeline): add bounded queue support
fix(buffer): preserve timestamps when forwarding frames
chore: update repository ignore rules
exp(pipeline): evaluate a shared worker scheduler
docs: define commit conventions
```

`exp` 表示探索，不表示能力已稳定可用。正文应说明待验证的问题、采用的方法、
已执行的检查和已知限制。保留并转为正式能力时，仍须满足正常的实现与文档要求；
实验前缀不能豁免评审或检查。

## 正文与尾注

必要时在标题后空一行写正文，说明变更原因、取舍和验证结果。不兼容的公共 API
或行为变更使用 `!`，例如 `feat(buffer)!: ...`，并添加 `BREAKING CHANGE:`
尾注，说明影响与迁移方式。

保留人类作者身份及已有共同作者署名。由 Codex 协助完成的提交，在末尾空一行后添加：

```text
Co-authored-by: Codex <noreply@openai.com>
```
