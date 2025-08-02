# Dev Container for C++ programming

This project creates an environment for C++ programming.

The easiest way to use this project is to "Reopen in Container" in VS Code. This will build the Dockerfile in the background and then re-open VS Code with custom extensions installed.

Alternatively, you can manually build the Docker image and attach to a container.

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
