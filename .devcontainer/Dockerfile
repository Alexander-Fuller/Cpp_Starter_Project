ARG VARIANT="noble"
FROM ubuntu:${VARIANT}
ARG GCC_VER="14"
ARG LLVM_VER="21"

# Restate the variant to use it later
ARG VARIANT

# Prevent interactive prompts
ARG DEBIAN_FRONTEND=noninteractive

# Install basics for adding repositories
RUN apt-get update -qq && \
    apt-get install -y --no-install-recommends \
        ca-certificates \
        curl \
        git \
        gnupg \
        lsb-release \
        software-properties-common \
        sudo \
        wget \
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/*

# Add LLVM/clang repository
RUN wget -qO- https://apt.llvm.org/llvm-snapshot.gpg.key | \
    gpg --dearmor > /usr/share/keyrings/llvm-archive-keyring.gpg && \
    echo "deb [signed-by=/usr/share/keyrings/llvm-archive-keyring.gpg] https://apt.llvm.org/${VARIANT}/ llvm-toolchain-${VARIANT}-${LLVM_VER} main" > /etc/apt/sources.list.d/llvm.list

# Add Kitware/CMake repository
RUN wget -qO- https://apt.kitware.com/keys/kitware-archive-latest.asc | \
    gpg --dearmor > /usr/share/keyrings/kitware-archive-keyring.gpg && \
    echo "deb [signed-by=/usr/share/keyrings/kitware-archive-keyring.gpg] https://apt.kitware.com/ubuntu/ ${VARIANT} main" > /etc/apt/sources.list.d/kitware.list

# Install development tools
RUN apt-get update -qq && \
    apt-get install -y --no-install-recommends \
        build-essential \
        clang-${LLVM_VER} \
        clang-tidy-${LLVM_VER} \
        clangd-${LLVM_VER} \
        cmake \
        g++-${GCC_VER} \
        gcc-${GCC_VER} \
        gcovr \
        gdb \
        libclang-${LLVM_VER}-dev \
        libclang-rt-${LLVM_VER}-dev \
        lld-${LLVM_VER} \
        lldb-${LLVM_VER} \
        llvm-${LLVM_VER}-dev \
        make \
        ninja-build \
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/*

# Set defaults. This makes 'gcc' point to gcc-14, 'clang' to clang-21, etc.
RUN update-alternatives --install /usr/bin/clang        clang       /usr/bin/clang-${LLVM_VER}      100 && \
    update-alternatives --install /usr/bin/clang-tidy   clang-tidy  /usr/bin/clang-tidy-${LLVM_VER} 100 && \
    update-alternatives --install /usr/bin/clang++      clang++     /usr/bin/clang++-${LLVM_VER}    100 && \
    update-alternatives --install /usr/bin/clangd       clangd      /usr/bin/clangd-${LLVM_VER}     100 && \
    update-alternatives --install /usr/bin/g++          g++         /usr/bin/g++-${GCC_VER}         100 && \
    update-alternatives --install /usr/bin/gcc          gcc         /usr/bin/gcc-${GCC_VER}         100 && \
    update-alternatives --install /usr/bin/gcov         gcov        /usr/bin/gcov-${GCC_VER}        100 && \
    update-alternatives --install /usr/bin/llvm-cov     llvm-cov    /usr/bin/llvm-cov-${LLVM_VER}   100

# Grant passwordless sudo for default user 'ubuntu'
RUN echo "ubuntu ALL=(ALL) NOPASSWD:ALL" > /etc/sudoers.d/ubuntu && \
    chmod 0440 /etc/sudoers.d/ubuntu

# Set the default user
USER ubuntu

CMD ["/bin/bash"]
