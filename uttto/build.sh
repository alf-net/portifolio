#!/usr/bin/env bash
set -euo pipefail

bash uttto/restore-assets.sh
rm -rf game
mkdir -p game

mapfile -t SOURCES < <(find uttto/src -maxdepth 1 -name '*.cpp' ! -name 'Source.cpp' ! -name 'Source_web.cpp' | sort)

em++ -std=c++17 -O3 -flto -ffast-math \
  -Iuttto/src \
  uttto/src/Source_web.cpp "${SOURCES[@]}" \
  -sUSE_SDL=2 \
  -sUSE_SDL_TTF=2 \
  -sUSE_SDL_MIXER=2 \
  -sSDL2_MIXER_FORMATS='["mp3"]' \
  -sALLOW_MEMORY_GROWTH=1 \
  -sINITIAL_MEMORY=134217728 \
  -sMAXIMUM_MEMORY=1073741824 \
  -sFORCE_FILESYSTEM=1 \
  -sASSERTIONS=1 \
  --preload-file uttto/assets@/assets \
  --shell-file uttto/web-shell.html \
  -o game/index.html

# GitHub Pages and browser caches can retain index.js/index.wasm/index.data
# after a deployment. Give every generated runtime asset the commit version
# while still allowing ?v=... to be used for a manual cache-busting test.
BUILD_VERSION="${GITHUB_SHA:-local}"
BUILD_VERSION="${BUILD_VERSION//[^A-Za-z0-9._-]/}"
if [ -z "$BUILD_VERSION" ]; then BUILD_VERSION="local"; fi
sed -i "s/__UTTTO_BUILD_VERSION__/${BUILD_VERSION}/g; s#src=index.js#src=index.js?v=${BUILD_VERSION}#g" game/index.html
