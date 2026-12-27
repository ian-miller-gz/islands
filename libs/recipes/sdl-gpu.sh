#!/usr/bin/env bash
source "$(dirname "${BASH_SOURCE[0]}")/common.sh"
SOURCE="$ROOT/submodules/SDL"
CHANGED=()
if [[ -z "$PLATFORM" && "$(uname -s)" == Linux ]]; then
  CHANGED=(-DCMAKE_PROJECT_SDL3_INCLUDE="$RECIPES/sdl-gpu/carry.cmake")
  for change in "$RECIPES"/sdl-gpu/*.patch; do
    file="$(sed -n '1s|^--- a/||p' "$change")"
    mkdir -p "$BUILD/changed/$(dirname "$file")"
    patch --quiet --output="$BUILD/changed/$file" "$SOURCE/$file" "$change"
  done
fi

cmake -S "$SOURCE" -B "$BUILD" -DCMAKE_BUILD_TYPE=$CMAKE_TYPE \
  ${TOOLCHAIN[@]+"${TOOLCHAIN[@]}"} \
  ${CHANGED[@]+"${CHANGED[@]}"} \
  -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
  -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TEST_LIBRARY=OFF \
  -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF -DSDL_INSTALL_DOCS=OFF
cmake --build "$BUILD" --parallel "$JOBS"
cp "$BUILD/libSDL3.a" "$HERE/"
finish "$HERE/libSDL3.a"
