# 0006 — Organize Source and Tests by Concept

## Status

Proposed

## Context

As the ray tracer grows, keeping every source file in one `src/` folder and
every test in one `tests/` folder makes related code harder to find. Concepts
such as math, geometry, materials, and rendering have matching implementation
and test files.

## Decision

Organize source files under `src/<concept>/` and matching tests under
`tests/<concept>/`. For example, the vector implementation is in
`src/math/vector.h` and `src/math/vector.cpp`, with its tests in
`tests/math/test_vector.cpp`.

Include paths start at `src/`, for example `#include "math/vector.h"`.

## Consequences

- Related implementation and test files are easier to locate.
- Include paths show the concept that owns a header.
- Moving or adding files requires keeping the CMake source lists, includes, and
  test layout in sync.
- A concept folder may initially contain only one file.
- The project does not use namespaces or separate public headers at this time.
