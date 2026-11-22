# 0008 — A Shape Has a Material

## Status

Accepted

## Context

Shapes need surface appearance and shading behaviour. A shape can use a flat
colour or a Lambert shader, and the same material can be shared by several
shapes. Coupling material selection directly to a shape type would create
many rigid combinations and would make adding a new shading technique affect
Sphere, Plane, and every future shape.

## Decision

Represent a shape and its material as separate classes. `Sphere` and `Plane`
compose a `shared_ptr<const Material>` and return it with their hit
information. `Trace` obtains the selected material from the hit and asks it to
shade the surface.

This keeps shape geometry responsible for intersections and material behaviour
responsible for shading. A shape can use any `Material` implementation without
changing its intersection code.

## Option not retained

Use inheritance for combinations of shape and material, such as subclasses
like `FlatSphere`, `LambertSphere`, `FlatPlane`, or `LambertPlane`.

This would duplicate shape geometry or require deep inheritance hierarchies
for every shape-material combination. It would make shared materials and new
shape or shading types harder to add.

## Consequences

- A sphere or plane holds a material independently of its geometry.
- Multiple shapes can share the same material instance.
- New materials can be added without changing `Shape`, `Sphere`, or `Plane`.
- New shapes can keep the existing material interface.
- Callers must provide a valid material when constructing a shape.
