# C++ Starter Project

[![CI](https://github.com/Alexander-Fuller/Cpp_Starter_Project/actions/workflows/ci.yml/badge.svg)](https://github.com/Alexander-Fuller/Cpp_Starter_Project/actions/workflows/ci.yml)
[![Validate Dev Container](https://github.com/Alexander-Fuller/Cpp_Starter_Project/actions/workflows/validate-devcontainer.yml/badge.svg)](https://github.com/Alexander-Fuller/Cpp_Starter_Project/actions/workflows/validate-devcontainer.yml)
[![codecov](https://codecov.io/github/Alexander-Fuller/Cpp_starter_project/graph/badge.svg?token=8EFJAWDE41)](https://codecov.io/github/Alexander-Fuller/Cpp_starter_project)
[![License: Unlicense](https://img.shields.io/badge/license-Unlicense-blue.svg)](https://unlicense.org/)

A starter project for C++ development. This repository provides a fully configured Docker [development container](https://containers.dev/), a CMake build system, unit testing with GoogleTest, sanitizers (ASan, UBSan, TSan), code coverage, and a GitHub CI pipeline for cross-platform testing.

This is a personal learning project; issues and PRs may be ignored. It is inspired by Jason Turner's excellent [cmake_template](https://github.com/cpp-best-practices/cmake_template), which is far more complete.

## What's Included

| Component     | Details                                                           |
|---------------|-------------------------------------------------------------------|
| OS            | Ubuntu 24.04 (Noble)                                              |
| Compilers     | GCC 14, Clang 21                                                  |
| Build system  | CMake 3.28+, Ninja                                                |
| Unit testing  | GoogleTest v1.17.0                                                |
| Sanitizers    | Address, UndefinedBehavior, Thread                                |
| Code coverage | gcovr, uploaded to Codecov                                        |
| CI            | Ubuntu (GCC + Clang), macOS (GCC + AppleClang), Windows (MSVC)    |
| C++ standard  | C++20                                                             |

## Getting Started

### Copy this repository

From the [GitHub page](https://github.com/Alexander-Fuller/Cpp_Starter_Project), click on the green "Use this template" button in the top-right corner. Then click "Create a new repository". Give it a name and choose visibility. Then click "Create repository". You now have your own copy of this repository in your GitHub account.

Click on the green "<> Code" button. Choose a method for cloning, and then clone the repository to your local machine. For instance, `git clone https://github.com/YOUR-ACCOUNT-NAME/YOUR-REPO.git`.

### Option 1: VS Code Dev Container

Open your new repository in VS Code: `cd YOUR-REPO; code .`

Install the [Dev Containers](https://marketplace.visualstudio.com/items?itemName=ms-vscode-remote.remote-containers) extension.

Click the prompt to **"Reopen in Container"** or press `F1` and search for "Reopen in Container".

VS Code will take care of the rest. The build takes a few minutes the first time. Afterward you will be in a fully configured development environment.

### Option 2: Manual Setup

Alternatively, in a terminal

```shell
# Build an image based on the Dockerfile
docker build --file ./.devcontainer/Dockerfile --tag=my_dev_container:latest .

# Create a new container based on the image and attach to it
docker container run -it my_dev_container:latest
```

This will put you in a bash session as user `ubuntu` with sudo privileges.

## Building and Testing

Run these commands from the project root inside the container.

### Standard debug build

```shell
# Configure and generate build files
cmake -S . -B ./build -DCMAKE_BUILD_TYPE=Debug

# Build the project
cmake --build ./build

# Run the tests
ctest --test-dir ./build --output-on-failure
```

### Sanitizers

Change the configuration step to enable sanitizers.

```shell
# Configure with ASan + UBSan
cmake -S . -B ./build -DENABLE_ASAN_UBSAN=ON
```

```shell
# Configure with TSan
cmake -S . -B ./build -DENABLE_TSAN=ON
```

ASan/UBSan and TSan are mutually exclusive. You cannot enable both simultaneously. This will cause a CMake error.

When compiling with gcc and TSan, Address Space Layout Randomization (ASLR) must be disabled. There is a check for this in tests/CMakeLists.txt.

### Code coverage

```shell
cmake -S . -B ./build -DENABLE_COVERAGE=ON
cmake --build ./build
ctest --test-dir ./build --output-on-failure

# Generate a coverage report (gcc)
gcovr -r . -f include/ -f src/ -e src/main.cpp --xml coverage.xml --xml-pretty -s
```

If compiling with Clang, append `--gcov-executable "llvm-cov gcov"` to the gcovr command.

gcov inserts counters into instrumented code. By default, these are not threadsafe. If the program is multithreaded, this can lead to data races on the counters, which TSan will correctly catch. If you want both code coverage and TSan, the code must be compiled with `-fprofile-update=atomic`. There is a check for this in CMakeLists.txt.

## License

This project is released into the public domain under the [Unlicense](https://unlicense.org/). Do whatever you want with it.
