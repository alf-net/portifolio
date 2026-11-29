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
  -sSDL2_MIXER_FORMATS='["mp3","wav"]' \
  -sALLOW_MEMORY_GROWTH=1 \
  -sINITIAL_MEMORY=67108864 \
  -sMAXIMUM_MEMORY=536870912 \
  -sFORCE_FILESYSTEM=1 \
  -sASSERTIONS=1 \
  --preload-file uttto/assets@/assets \
  --shell-file uttto/web-shell.html \
  -o game/index.html
