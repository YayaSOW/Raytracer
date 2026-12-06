# Domain model

This class diagram describes the current ray-tracer types and their main
relationships. The companion [`domain-model.mdj`](./domain-model.mdj) is the
same model in StarUML format.

```mermaid
classDiagram
    direction LR

    class Vector {
        -double _x
        -double _y
        -double _z
        +x() double
        +y() double
        +z() double
        +length() double
        +normalised() Vector
        +dot(other: Vector) double
        +cross(other: Vector) Vector
        +operator+(other: Vector) Vector
        +operator-(other: Vector) Vector
        +operator*(scalar: double) Vector
    }

    class Colour {
        -double _r
        -double _g
        -double _b
        +r() double
        +g() double
        +b() double
    }

    class Ray {
        -Vector _origin
        -Vector _direction
        +origin() Vector
        +direction() Vector
        +at(t: double) Vector
    }

    class Hit {
        +double t
        +Vector point
        +Vector normal
        +shared_ptr~const Material~ material
    }

    class Shape {
        <<abstract>>
        +hit(ray: Ray) optional~Hit~
    }

    class Sphere {
        -Vector _center
        -double _radius
        -shared_ptr~const Material~ _material
        +center() Vector
        +radius() double
        +material() Material
        +hit(ray: Ray) optional~Hit~
    }

    class Plane {
        -Vector _point
        -Vector _normal
        -shared_ptr~const Material~ _material
        +hit(ray: Ray) optional~Hit~
    }

    class Triangle {
        -Vector _a
        -Vector _b
        -Vector _c
        -shared_ptr~const Material~ _material
        +Triangle(a: Vector, b: Vector, c: Vector, material: shared_ptr~const Material~)
        +hit(ray: Ray) optional~Hit~
    }

    class Scene {
        -Vector _toLight
        -Shape[] _shapes
        +Scene(toLight: Vector)
        +toLight() Vector
        +add(shape: unique_ptr~Shape~) void
        +nearestHit(ray: Ray) optional~Hit~
    }

    class HitInfo {
        +Vector point
        +Vector normal
        +shared_ptr~const Material~ material
    }

    class Light {
        -Vector _position
        -Colour _colour
        +position() Vector
        +colour() Colour
    }

    class Material {
        <<abstract>>
        -Colour _colour
        +Material(colour: Colour)
        +colour() Colour
        +shade(normal: Vector, toLight: Vector) Colour
        +shade(hitInfo: HitInfo, light: Light) Colour
    }

    class FlatShader {
        +shade(hitInfo: HitInfo, light: Light) Colour
    }

    class LambertShader {
        +shade(hitInfo: HitInfo, light: Light) Colour
    }

    class Trace {
        +trace(ray: Ray, scene: Scene) Colour
    }

    class Camera {
        -Vector _position
        -double _screenWidth
        +position() Vector
        +direction() Vector
        +rayThroughCenter() Ray
        +rayThroughPixel(column: int, row: int, imageWidth: int, imageHeight: int) Ray
        +render(scene: Scene, width: int, height: int) Image
    }

    class Image {
        -unsigned int _width
        -unsigned int _height
        -Colour[] _pixels
        +width() unsigned int
        +height() unsigned int
        +setPixel(x: unsigned int, y: unsigned int, colour: Colour) void
        +pixel(x: unsigned int, y: unsigned int) Colour
    }

    class ImageSaver {
        <<abstract>>
        +save(image: Image, outputPath: string) void
    }

    class PngSaver {
        +save(image: Image, outputPath: string) void
    }

    class JpegSaver {
        -int _quality
        +JpegSaver(quality: int = 90)
        +save(image: Image, outputPath: string) void
    }

    Shape <|-- Sphere
    Shape <|-- Plane
    Shape <|-- Triangle
    Material <|-- FlatShader
    Material <|-- LambertShader
    ImageSaver <|-- PngSaver
    ImageSaver <|-- JpegSaver

    Scene "1" *-- "0..*" Shape : owns
    Sphere --> Material : shared material
    Plane --> Material : shared material
    Triangle *-- Material : shared material
    Triangle --> Vector : vertices
    Hit --> Material : shared material
    HitInfo --> Material : shared material
    Material --> Colour : stores
    Light --> Vector : position
    Light --> Colour : colour
    Ray --> Vector : origin and direction
    Sphere --> Vector : center
    Plane --> Vector : point and normal
    Scene --> Vector : sun direction
    Image "1" *-- "0..*" Colour : stores pixels
    Camera --> Vector : position
    Camera ..> Scene : renders
    Camera ..> Trace : traces each pixel
    Trace ..> Scene : finds nearest hit
    Trace ..> Material : shades hit
    Material ..> HitInfo : legacy shade overload
    Material ..> Light : legacy shade overload
    ImageSaver ..> Image : saves
```
