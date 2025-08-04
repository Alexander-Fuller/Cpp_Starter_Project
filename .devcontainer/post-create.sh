#!/bin/bash

echo "Running post-create script..."

lsb_release -a
gcc --version
clang --version
mkdir build
cmake -S . -B ./build
cmake --build ./build
./build/App

echo "Post-create script finished."