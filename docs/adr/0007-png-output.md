# 0007 — Save Images as PNG with LodePNG

## Status

Accepted

## Context

Rendered images need to be saved in a format that common image viewers can
open. Writing an image format directly would add format-specific code to the
ray tracer, while an external library can handle PNG encoding.

## Decision

Save images as PNG using LodePNG, fetched by CMake and pinned to commit
`7b2893e35891c0c85bee5595caafaf3c2044b409`.

Keep the library behind the `ImageSaver` interface in `src/io/`; the
`PngSaver` implementation in `src/io/png_saver.cpp` is the only project code
that uses LodePNG.

## Consequences

- Rendered images can be opened in common image viewers.
- `ImageSaver` keeps PNG-specific encoding out of code that produces or
  requests saved images.
- Adding another output format requires another `ImageSaver` implementation.
- CMake must fetch the pinned LodePNG revision during configuration, which
  requires network access when the dependency is not already available.
- Updating LodePNG requires changing the pinned commit in `CMakeLists.txt`.
