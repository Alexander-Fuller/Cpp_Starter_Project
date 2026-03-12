#!/usr/bin/env bash

# Exit immediately if a command fails
set -e

echo "Running post-create script as user: $(whoami)"

echo
echo "--------------------"
echo "System Information"
echo "--------------------"
lsb_release -a

echo
echo "--------------------"
echo "g++ Version"
echo "--------------------"
g++ --version

echo
echo "--------------------"
echo "clang++ Version"
echo "--------------------"
clang++ --version

echo
echo "--------------------"
echo "Configuring and Building Project"
echo "--------------------"
cmake -S . -B ./build -G Ninja \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_C_COMPILER=gcc \
  -DCMAKE_CXX_COMPILER=g++ \
  -DENABLE_ASAN_UBSAN=ON \
  -DENABLE_COVERAGE=ON

cmake --build ./build

echo
echo "--------------------"
echo "Running tests"
echo "--------------------"
ctest --test-dir ./build --output-on-failure

echo
echo "--------------------"
echo "Generating Coverage Report"
echo "--------------------"
gcovr \
  --root . \
  --filter include/ \
  --filter src/ \
  --exclude src/main.cpp \
  --xml coverage.xml \
  --xml-pretty \
  --print-summary

echo
echo "Post-create script finished."