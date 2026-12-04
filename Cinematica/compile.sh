#!/bin/bash

NOMBRE="${1%.cpp}"

echo "Compilando $1 -> $NOMBRE ..."

clang++ "$1" -o "$NOMBRE" -std=c++17 \
    -I/opt/homebrew/include \
    -L/opt/homebrew/lib \
    -lraylib \
    -framework OpenGL \
    -framework Cocoa \
    -framework IOKit \
    -framework CoreVideo

