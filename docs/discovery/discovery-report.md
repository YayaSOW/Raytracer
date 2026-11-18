# Discovery report

## Problem statement

the Film studio needs reliable, maintainable and extensible rendering software because AI-generated code can produce functional but difficult-to-maintain systems, making it challenging for development teams to understand and fix software failures.  

## Client interview summary

### How the studio renders today

**Need:** A renderer that works on the studio's existing infrastructure: CPU only, run on a render farm of up to 100 machines, and fed by a standard scene file, with no user interface.

> **Q ([William Vandal]):** "Do you need an interface, or can it be done without"
>
> **A:** "No. Generally what happens is that a standard file is created, saved by the designer, that file is added to the render queue and the rendering process is launched."

**My conclusion:** This is software that operates without a graphical user interface; you input a scene file, and it produces an image. There is no graphical user interface.

### What went wrong last time

**Need:** When an image contains an anomaly, the team must be able to find out why and fix it, even when the original author is gone.

> **Q ([reformuled by kevin]):** "Can you tell us about the last time your rendering broke?"
>
> **A:** "It was six months ago, and it's why we opened this project. We noticed black artifacts in the images and the render time doubled. We asked our team why, and nobody could tell us. In the end we had to buy a commercial licence that cost us a lot of money, and we delivered three weeks later."

**My conclusion:** Reliability means two testable properties for this client: determinism (same input, same output) and diagnosability (an anomaly can be traced to its cause within the day). The "author left the team" story shows that knowledge must not depend on one person, which makes documentation, tests and readable code actual requirements.

### Open questions

- What is the exact scene file format used by the studio?
- What image formats should the renderer generate?
- What happens when a rendering job fails?

## State of the art

| Solution | Maker | Licence | Pricing (date checked) | Capabilities | Sources |
|---|---|---|---|---|---|
| Blender | Blender Foundation | GPL | Free (checked 2026-11-16) | CPU/GPU path tracing | [Blender](https://www.blender.org/) |
| Maya | Autodesk | Proprietary | $2,010/year (checked 2026-11-16) | Full 3D package with Arnold integration | [Autodesk](https://www.autodesk.com/products/maya/buy) |

Existing solutions already provide advanced ray tracing and are used in professional production. However, Maya is proprietary and per-seat: the client spent over $2M on licenses and made a loss on its last project, and adding a feature goes through the vendor (six months to a year, or a refusal). Blender is free and open source, but it is a general-purpose 3D package, not a headless renderer built for the client's automated farm workflow. Neither fits the client's requirements: an open-source, maintainable, extensible renderer within a €500,000 budget.

## What is ray tracing?

Ray tracing is a computer graphics technique used to generate realistic images of 3D scenes by simulating the behaviour of light. The process starts with a camera that generates rays into the scene and the renderer checks whether these rays intersect with objects and calculates how light interacts with their surfaces.

**Sources:**
- Getting started: https://pbr-book.org/4ed/Introduction
- Wikipedia: https://en.wikipedia.org/wiki/Ray_tracing

## What is C++?

C++ is a compiled, object-oriented language; compared to Java, which uses generics, it features manual memory management, value semantics, a header-file and compilation model, and templates (as opposed to Java's generics).

### Programming paradigms

C++ is a compiled, multi-paradigm programming language. It supports procedural, object-oriented and generic programming. It also provides functional programming features.

Compared to Java, which I have already worked with, C++ offers more control over memory management and object lifetimes. It also uses templates for generic programming instead of Java's generics. Another important difference is its compilation model, which uses header files and source files.

These features make C++ flexible and powerful, but they also require a good understanding of memory management and software architecture.

### What to watch out for

Coming from C, which I have already used for several programming exercises, I understand some of the low-level concepts of C++. However, I need to pay particular attention to memory ownership, object lifetimes, pointers, references and undefined behaviour.

Unlike Java, C++ gives the programmer more control over resource management. Modern C++ provides tools such as smart pointers and RAII, but understanding how objects are created, used and destroyed remains essential.

I also need to understand the compilation model and how header files and source files work together.

### Shaping the domain model

I can use classes and structures to represent these concepts and define their responsibilities. Composition can help organise relationships between objects, while encapsulation can protect their internal data.

I also need to consider memory ownership and object lifetimes when designing these relationships. My goal is to build a clear and maintainable domain model that can be extended as the renderer evolves.

**Sources:** 

[Microsoft Learn - C++ documentation ] (https://learn.microsoft.com/fr-fr/cpp/cpp/?view=msvc-170)
[This is an external link to Verify C++ syntax and functionality] (https://fr.cppreference.com/cpp)