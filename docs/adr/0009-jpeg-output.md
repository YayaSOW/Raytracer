# 0009 — JPEG Output with stb_image_write

## Status

Accepted

## Context

The preview tool accepts JPEG, while the renderer currently saves PNG.
JPEG encoding should work without a system-installed dependency.

## Decision

Vendor stb_image_write v1.19 in `third_party/stb/` and compile its
implementation once as the static `stb_image_write` library. Keep encoding
behind `ImageSaver` in `JpegSaver`; share RGB byte conversion with `PngSaver`.

## Consequences

- Builds without an additional system dependency.
- JPEG encoding remains isolated from rendering and PNG output.
- JPEG is lossy and has no alpha channel; tests check file validity, not exact pixels.
- Updating stb_image_write requires replacing the vendored header.
