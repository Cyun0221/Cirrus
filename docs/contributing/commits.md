# Commit Conventions

**English** | [简体中文](commits.zh-CN.md)

## Format

Use this format for new commits and PR titles used for squash merges:

```text
type(scope): description
```

The type is required and lowercase; the scope is optional. Use a short English
description in the imperative, without a trailing period. Name the affected area
in the scope, for example `buffer`, `pipeline`, `caps`, or `docs`. Keep each commit
focused on one coherent change. Existing history does not need rewriting.

## Types

| Type | Use for |
|---|---|
| `feat` | A new usable capability or extension of existing behavior |
| `fix` | Correcting incorrect behavior |
| `chore` | Repository maintenance and development tooling |
| `exp` | An experimental implementation or investigation; a project-specific type |
| `docs` | Documentation-only changes |
| `test` | Adding or changing tests without production behavior changes |
| `refactor` | Restructuring code without changing observable behavior |
| `perf` | Improving performance while preserving behavior |
| `build` | Build system, compiler options, or dependency changes |
| `ci` | CI workflows and automation |
| `style` | Formatting-only changes |
| `revert` | Reverting a previous change; identify the reverted commit in the body |

Select the type by the change's primary purpose. A fix with regression tests is
still `fix`; documentation for a new feature may accompany its `feat` commit.

## Examples and experimental work

```text
feat(pipeline): add bounded queue support
fix(buffer): preserve timestamps when forwarding frames
chore: update repository ignore rules
exp(pipeline): evaluate a shared worker scheduler
docs: define commit conventions
```

`exp` records exploration, not a stable capability. Its body should state the
question, approach, checks performed, and known limitations. A retained experiment
must later meet the normal implementation and documentation requirements; the
prefix does not exempt it from review or checks.

## Body and trailers

When necessary, separate the body from the subject with a blank line and explain
why the change is needed, tradeoffs, and verification results. Mark incompatible
public API or behavior changes with `!`, such as `feat(buffer)!: ...`, and add a
`BREAKING CHANGE:` footer explaining the impact and migration.

Preserve human authorship and existing co-author trailers. For Codex-assisted
commits, include this trailer after a blank line:

```text
Co-authored-by: Codex <noreply@openai.com>
```
