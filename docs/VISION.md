# Cirrus: Project Vision

**English** | [简体中文](VISION.zh-CN.md)

## Positioning

Cirrus is a modern C++ media framework designed from the ground up. Through
consistent public interfaces and optional modules, it helps developers establish
media frame transport and processing pipelines at low cost. Its long-term goal
is to progressively cover most commonly used GStreamer capabilities and address
scenarios that existing approaches do not adequately serve.

## Practical purpose

Cirrus serves developers building real media applications. After integrating the
framework, developers should be able to connect components and get frames flowing
quickly through its public interfaces. Readability supports that purpose and the
project's long-term maintainability.

## What lightweight means

The name Cirrus refers to the light, wispy cloud. Lightness means low adoption,
build, configuration, and runtime costs while supporting rich functionality.

Capabilities are modular and selectable. Applications should, as far as practical,
bear only the dependencies and costs of the capabilities they choose. Shared
interfaces should reduce repeated work at frame transport and processing
boundaries. Simple frame transport should remain easy as capabilities grow.

## Start from scratch, without legacy baggage

Cirrus takes a greenfield approach, building a media framework from scratch.
It learns from existing frameworks without inheriting their historical
architectures, old interfaces, or compatibility burdens, establishing its
foundations around today's media processing needs.

## Documentation language

English is the primary language for external publication; Chinese is formally
supported. Formal documentation is maintained in both languages. Discussion and
design drafts may start in either language. Translations that lag behind their
source must state that status explicitly.
