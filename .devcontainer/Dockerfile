ARG VARIANT="noble"
FROM ubuntu:${VARIANT}
LABEL maintainer="Alexander Fuller <alex.fuller1@gmail.com>"
LABEL description="Ubuntu environment for C++ programming"

# Restate the variant to use it later on in the llvm and cmake installations
ARG VARIANT

# Install necessary packages available from standard repos
RUN apt-get update -qq
RUN export DEBIAN_FRONTEND=noninteractive && apt-get install -y --no-install-recommends \
    apt-utils \
    # build-essential \
    ca-certificates \
    # curl \
    # doxygen \
    # doxygen-doc \
    file \
    git \
    gpg-agent \
    # libboost-all-dev \
    make \
    ninja-build \
    openssh-client \
    rsync \
    software-properties-common \
    # valgrind \
    wget \
    zip

RUN update-ca-certificates

# Add GNU Compiler Collection
ARG GCC_VER="14"
RUN add-apt-repository -y ppa:ubuntu-toolchain-r/test
RUN apt-get install -y --no-install-recommends \
    g++-${GCC_VER} \
    gcc-${GCC_VER} \
    gdb

# Set default gcc
RUN update-alternatives --install /usr/bin/gcc gcc $(which gcc-${GCC_VER}) 100
RUN update-alternatives --install /usr/bin/g++ g++ $(which g++-${GCC_VER}) 100

# Add LLVM tools
ARG LLVM_VER="19"
ARG LLVM_URL="http://apt.llvm.org/${VARIANT}/"
ARG LLVM_PKG="llvm-toolchain-${VARIANT}-${LLVM_VER}"
RUN wget -O - https://apt.llvm.org/llvm-snapshot.gpg.key | apt-key add - 2>/dev/null
RUN add-apt-repository -y "deb ${LLVM_URL} ${LLVM_PKG} main"
RUN apt-get update -qq
RUN apt-get install -y --no-install-recommends \
        clang-${LLVM_VER} \
        clang-tidy-${LLVM_VER} \
        clangd-${LLVM_VER} \
        libclang-${LLVM_VER}-dev \
        lld-${LLVM_VER} \
        lldb-${LLVM_VER} \
        llvm-${LLVM_VER}-dev

# Set default clang
RUN update-alternatives --install /usr/bin/clang        clang       $(which clang-${LLVM_VER})          100
RUN update-alternatives --install /usr/bin/clang++      clang++     $(which clang++-${LLVM_VER})        100
RUN update-alternatives --install /usr/bin/clang-tidy   clang-tidy  $(which clang-tidy-${LLVM_VER})     1

# Add current cmake/ccmake, from Kitware
ARG CMAKE_URL="https://apt.kitware.com/ubuntu/"
RUN wget -O - https://apt.kitware.com/keys/kitware-archive-latest.asc 2>/dev/null | gpg --dearmor - | tee /usr/share/keyrings/kitware-archive-keyring.gpg >/dev/null
RUN apt-add-repository -y "deb [signed-by=/usr/share/keyrings/kitware-archive-keyring.gpg] ${CMAKE_URL} ${VARIANT} main" | tee /etc/apt/sources.list.d/kitware.list >/dev/null
# RUN apt-get update -qq
# RUN apt-get install -y --no-install-recommends cmake cmake-curses-gui

# Clean up cached apt data
RUN apt-get autoremove -y && apt-get clean && rm -rf /var/lib/apt/lists/*

# Set the working directory inside the container.
WORKDIR /project

# Configure bash-completion for the root user.
# This ensures that tab autocompletion works automatically when you exec into the container.
# For other users, you might need to add similar lines to their respective .bashrc files.
RUN echo 'if [ -f /etc/bash_completion ]; then . /etc/bash_completion; fi' >> /root/.bashrc

CMD ["/bin/bash"]