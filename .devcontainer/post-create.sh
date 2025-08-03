#!/bin/bash

echo "Running post-create script..."

lsb_release -a
gcc --version
clang --version

echo "Post-create script finished."