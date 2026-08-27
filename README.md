# Ray Tracer

A physically-based ray tracer written from scratch in C++17, inspired by *Ray Tracing in One Weekend*. It simulates the physics of light — rays bounce off surfaces, reflect in mirrors, and bend through glass — to render photorealistic images with no third-party rendering libraries.

## Features

- **Ray–object intersection**: analytic ray–sphere intersection, plus a shared ray–plane intersection behind both `quad` (parallelogram) and `triangle` primitives
- **Materials**: Lambertian diffuse, metal (with an adjustable fuzz parameter for brushed vs. polished finishes), and dielectric glass (refraction via Snell's law, Fresnel reflectance via the Schlick approximation, total internal reflection at grazing angles)
- **Camera**: fully positionable (location, look-direction, up-vector, field of view), with depth-of-field/defocus blur and anti-aliasing via multiple randomly jittered samples per pixel
- **Scene composition**: pyramids built from triangles, boxes built from quads, and a procedurally generated scene mixing spheres, pyramids, and boxes with randomized size, position, and material

## Build & run

```
cmake -S . -B build
cmake --build build
./build/raytracing > output.ppm
```

The renderer writes a PPM image to standard output. Convert it to PNG with any image tool, e.g. on macOS:

```
sips -s format png output.ppm --out output.png
```

## Sample output

![sample render](output.png)
