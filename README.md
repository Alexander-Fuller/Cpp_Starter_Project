# Dev Container for C++ programming

This project creates an environment for C++ programming.

## Docker instructions

Run this in the terminal:

```bash
docker build --file ./.devcontainer/Dockerfile --tag=my_dev_container:latest .
docker container run -it my_dev_container:latest
```

This will put you in a `bash` session in an Ubuntu Docker container.

## CMake instructions

Configure and build using these commands:

```bash
mkdir build
cmake -S . -B ./build
cmake --build ./build
```
