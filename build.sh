#!/bin/bash
# Скрипт компиляции C++ в WebAssembly с Embind

emcc calculator.cpp -o calculator.js \
  -s WASM=1 \
  -s ALLOW_MEMORY_GROWTH=1 \
  --bind \
  -O3
