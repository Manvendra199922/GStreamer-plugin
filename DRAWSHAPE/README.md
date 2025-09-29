# GStreamer DrawShape Plugin & Template Repository

This repository contains a **template for GStreamer projects** along with a working example of a **custom GStreamer plugin** (`drawshape`) and a simple **application** (`gst-app`).  
It serves as both a **learning resource** and a **starting point** for building your own GStreamer-based applications and plugins.

---

## Contents

- **gst-app**  
  A basic Meson-based layout for writing a GStreamer application.  
  Includes a sample program (`main.c`) demonstrating how to use the `drawshape` plugin in a pipeline.

- **gst-plugin**  
  A basic Meson-based layout with implementation of the **`drawshape` filter element**.  
  This plugin demonstrates how to create a custom element in C that processes NV12 video buffers and draws configurable shapes (rectangle, circle, etc.).

---

## Features of `drawshape`

- Draws **rectangles** and **circles** on NV12 video frames  
- Configurable **position (x, y), width, height, color, alpha blending, and fill mode**  
- Written in pure C with GStreamer API  
- Can be used both via `gst-launch-1.0` and inside applications  

---

## License

This code is provided under the **MIT License**.  
You can freely use, modify, and distribute this code in your own projects.  

We recommend using **LGPL** for applications and plugins in production, due to multimedia licensing and patent considerations. See [GStreamer Licensing](https://gstreamer.freedesktop.org/documentation/frequently-asked-questions/licensing.html) for more details.

---

## Building the Project

### 1. Install Dependencies

On Ubuntu/Debian:

```bash
sudo apt update
sudo apt install build-essential meson ninja-build pkg-config \
                 libgstreamer1.0-dev libgstreamer-plugins-base1.0-dev

