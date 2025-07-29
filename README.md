# Dev Container for C++ programming

This project creates an environment for C++ programming.

## Docker instructions

Run this in the terminal:

```bash
docker build --file ./Dockerfile --tag=image_name .
docker container run -it --name container_name image_name
```

This will put you in a `bash` session in an Ubuntu Docker container.

## CMake instructions

Configure and build using these commands:

```bash
mkdir build
cmake -S . -B ./build
cmake --build ./build
```
