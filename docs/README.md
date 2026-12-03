# Cirrus Documentation

**English** | [简体中文](README.zh-CN.md)

Read the [project vision](VISION.md) for Cirrus's positioning and purpose, then
explore the documentation below as needed.

## Organization

| Location | Question answered | Contents |
|---|---|---|
| [VISION.md](VISION.md) | What is Cirrus for? | Project positioning and practical purpose |
| [constitution/](constitution/README.md) | What principles must endure? | Project principles, tradeoffs, and amendment rules |
| [architecture/](architecture/README.md) | How does it work today? | Current structure, contracts, and mechanisms |
| [decisions/](decisions/README.md) | Why was a choice made? | Architecture decision records (ADRs) |
| [discussions/](discussions/README.md) | What ideas and questions are being explored? | Informal notes and discussion records; Chinese is welcome |
| [proposals/](proposals/README.md) | What change is being considered? | Requests for comments (RFCs) and alternatives |
| [roadmap/](roadmap/README.md) | What should happen next? | Priorities, milestones, and acceptance criteria |
| [guides/](guides/README.md) | How do I use it? | Getting started, integration, extension, and debugging |
| [contributing/](contributing/README.md) | How do I contribute? | Development workflow and contribution conventions |

The repository README introduces Cirrus and gives runnable commands. `AGENTS.md`
provides concise instructions for coding agents and links to shared documentation.

## Existing documents

- [M1 design notes](architecture/m1-design.md): prototype choices and preliminary directions.
- [Commit conventions](contributing/commits.md): commit types, message format, and attribution.

## Language and file placement

English is the primary publication language; Chinese is formally supported.
Formal documents have paired versions. Discussion and design drafts may begin in
either language; translations that fall behind must say so.

Keep language versions together: `topic.md` and `topic.zh-CN.md`. Each directory's
`README.md` and `README.zh-CN.md` serve as its entry points. Use descriptive
lowercase filenames with hyphens. Keep topic-specific images and other supporting
assets near the document in an `assets/` subdirectory when needed.

Architecture describes implemented behavior, proposals describe possible changes,
and roadmaps describe intent. Keep those distinctions clear. Detailed structure,
templates, numbering, and review procedures remain to be agreed.
