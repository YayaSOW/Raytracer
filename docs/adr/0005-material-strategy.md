# 0005 — Use the Strategy Pattern for Materials

## Status

Proposed

## Context

The ray tracer needs to calculate a surface colour when a ray hits an object.
Different shading techniques, such as flat colour and Lambert shading, need
different calculations. Putting those calculations in `Trace` or `Sphere`
would make those classes responsible for choosing and implementing shading
behaviour.

## Decision

Represent shading behaviour with an abstract `Material` class. Its `shade`
function receives a `HitInfo` and a `Light` and returns a `Colour`.
Implement each shading technique as a separate material, such as
`FlatShader` and `LambertShader`.

`Sphere` stores a shared pointer to a `const Material`. `Trace` asks the
material to shade a hit rather than implementing a shading technique itself.

## Consequences

- New shading techniques can be added as `Material` implementations without
  adding shading branches to `Trace`.
- A sphere can use any material implementation, and multiple spheres can share
  the same material.
- The material interface depends on hit information and a light, keeping the
  shading inputs explicit.
- Each material implementation adds a class and uses virtual dispatch.
- The project currently has only flat and Lambert shading; the abstraction may
  be more structure than needed while there are few techniques.
