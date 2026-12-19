#!/bin/sh
# Genera dist/anteprima.png
cd "$(dirname "$0")/.." && mkdir -p dist
g++ -std=gnu++17 -Wall -O2 -fsanitize=undefined -Ilib/pet tools/preview.cpp lib/pet/canvas.cpp lib/pet/facedraw.cpp -o dist/preview && dist/preview dist/a.ppm && python3 tools/ppm2png.py dist/a.ppm dist/anteprima.png && rm dist/a.ppm dist/preview
