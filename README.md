# 4ZT

[4ZT.aloyak.dev](https://4zt.aloyak.dev)

<div align="center">
  <img src="showcase/videodemo_2.webp" alt="cornell box 2" width="450"/>
</div>

> converted to webp for better compression (there's a known bug in the render too, working on it!) 

## Overview
4ZT is a physically based offline path tracer rendering engine. It is designed to be a simple and easy to use library for rendering applications. The engine's renderer is an abstract class that has a multithreaded CPU implemenation and also a GPU (Vulkan) implementation

The engine is still in development and is missing some features, like a proper denoiser, but it is already capable of rendering complex scenes with a good performance. Contributions are welcome

### Features
- Image (JPEG, PNG, PPM, HDR and EXR) and Video (MP4, MKV, GIF) outputs
- Multithreaded CPU and GPU compute renderers
- Full PBR materials (Metal, Dielectric, Lambertian)
- BVH acceleration structure
- HDR output

## Project Structure
This repository contains the following projects:
- `raytracer`: The core rendering engine library
- `standalone`: A simple headless demo application that renders the demo scene right away

> The `scout` editor project is now a separate project!

Compiling requires CMake 4.0 and a C++20 compatible compiler, as well as the slang shader compiler. The rest of the dependencies are included with cmake's FetchContent modules. All features are tested on Fedora 45

## Demo Usage 

The demo application (the `standalone` project) can be controlled with command line arguments. The following command line arguments are available:

```
--help: Show this help message
--demo <index>: Select a demo scene to render (1 to 4 or 0 for ALL)
--gpu <device_index>: Use GPU for rendering (default is AUTO)
--cpu <num_threads>: Use CPU for rendering (default is 4 threads)
```

## Comparison
Side by side with Blender Cycles (Blender 5.2.3 LTS)

Blender project file: `showcase/comparison/blender_scene.blend`
<div align="center">

  4ZT             |  Blender Cycles
:-------------------------:|:-------------------------:
![](showcase/comparison/4zt_out.jpg) 07.857s | ![](showcase/comparison/blender_out.jpg) 61.502s
</div>

> [!WARNING]  
> This might not be a fair comparison! Although it was as similar as I managed to make it

#### Comparison Settings
- Render Device: **GPU** (RX 7900 XT)
- Resolution: **1000x1000**, FOV: **40°**
- Samples per Pixel: **10000**
- Max Depth: **50**
- Denoising: **OFF**

## Showcase
All these files might be rendered with different settings and old versions of the engine

<table>
  <tr>
    <td><img src="showcase/videodemo.gif" alt="video demo" width="200"/></td>
    <td><img src="showcase/cornellbox_2.jpg" alt="cornell box 2" width="200"/></td>
  </tr>
  <tr>
    <td><img src="showcase/cornellbox_1.jpg" alt="cornell box 1" width="200"/></td>
    <td><img src="showcase/showcase.jpg" alt="showcase" width="200"/></td>
  </tr>
</table>

## Scout Editor

This was supposed to be a real time "editor" for the engine, but it is still in development and has been moved out of this repository. It is now a separate project that is not yet public. The editor allows you to setup a scene in a more interactive way rather than writing the scene in code

## License
This project is licensed under the MIT License. See `LICENSE` for more information.

## Acknowledgements
Resources that helped a lot
- [Ray Tracing in One Weekend Series](https://raytracing.github.io/)
- [Physically Based Rendering:From Theory To Implementation](https://pbr-book.org/)