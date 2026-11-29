# RayEngine browser build

This directory is compiled by `.github/workflows/build-uttto.yml`.

The source is the SDL2 RayEngine project ported to Emscripten. The build
preloads `assets/` into the browser's virtual filesystem and publishes the
generated Emscripten page as `game/index.html`.

The `gta6.mp4` file is intentionally excluded from the staged assets.
