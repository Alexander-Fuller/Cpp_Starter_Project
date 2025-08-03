# Ubuntu version: focal (20.04), noble (24.04)
ARG VARIANT="noble"
FROM ubuntu:${VARIANT}

# Restate the variant to use it later on in the llvm and cmake installations
ARG VARIANT
ARG GCC_VER="14"

# Install necessary packages available from standard repos
ARG DEBIAN_FRONTEND=noninteractive
RUN apt-get update -qq && \
    apt-get install -y --no-install-recommends \
        apt-utils \
        file \
        g++-${GCC_VER} \
        gcc-${GCC_VER} \
        gdb \
        git \
        gpg-agent \
        make \
        ninja-build \
        openssh-client \
        software-properties-common \
        wget && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*

# Add LLVM compiler collection
ARG LLVM_VER="19"
ENV LLVM_URL="http://apt.llvm.org/${VARIANT}/"
ENV LLVM_PKG="llvm-toolchain-${VARIANT}-${LLVM_VER}"
RUN wget -O - https://apt.llvm.org/llvm-snapshot.gpg.key | apt-key add - 2>/dev/null && \
    add-apt-repository -y "deb ${LLVM_URL} ${LLVM_PKG} main" && \
    apt-get install -y --no-install-recommends \
        clang-${LLVM_VER} \
        clang-tidy-${LLVM_VER} \
        clangd-${LLVM_VER} \
        libclang-${LLVM_VER}-dev \
        lld-${LLVM_VER} \
        lldb-${LLVM_VER} \
        llvm-${LLVM_VER}-dev && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*

# Set defaults
RUN update-alternatives --install /usr/bin/clang        clang       $(which clang-${LLVM_VER})      100 && \
    update-alternatives --install /usr/bin/clang-tidy   clang-tidy  $(which clang-tidy-${LLVM_VER}) 1   && \
    update-alternatives --install /usr/bin/clang++      clang++     $(which clang++-${LLVM_VER})    100 && \
    update-alternatives --install /usr/bin/g++          g++         $(which g++-${GCC_VER})         100 && \
    update-alternatives --install /usr/bin/gcc          gcc         $(which gcc-${GCC_VER})         100

# Add CMake
ENV CMAKE_URL="https://apt.kitware.com/ubuntu/"
RUN wget -O - https://apt.kitware.com/keys/kitware-archive-latest.asc 2>/dev/null | gpg --dearmor - | tee /etc/apt/trusted.gpg.d/kitware.gpg >/dev/null && \
    apt-add-repository -y "deb ${CMAKE_URL} ${VARIANT} main" && \
    apt-get install -y --no-install-recommends cmake && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*


# Install include-what-you-use
ENV IWYU=/home/iwyu
ENV IWYU_BUILD=${IWYU}/build
ENV IWYU_SRC=${IWYU}/include-what-you-use
RUN mkdir -p ${IWYU_BUILD} && \
    git clone --depth 1 --branch clang_${LLVM_VER} https://github.com/include-what-you-use/include-what-you-use.git ${IWYU_SRC} && \
    CC=clang-${LLVM_VER} CXX=clang++-${LLVM_VER} cmake \
    -S ${IWYU_SRC} \
    -B ${IWYU_BUILD} \
    -G "Unix Makefiles" \
    -DCMAKE_PREFIX_PATH=/usr/lib/llvm-${LLVM_VER} && \
    cmake --build ${IWYU_BUILD} -j && \
    cmake --install ${IWYU_BUILD}

# Per https://github.com/include-what-you-use/include-what-you-use#how-to-install:
# `You need to copy the Clang include directory to the expected location before
#  running (similarly, use include-what-you-use -print-resource-dir to learn
#  exactly where IWYU wants the headers).`
RUN mkdir -p $(include-what-you-use -print-resource-dir 2>/dev/null) && \
    ln -s $(readlink -f /usr/lib/clang/${LLVM_VER}/include) $(include-what-you-use -print-resource-dir 2>/dev/null)/include

## Clean up cached apt data we don't need anymore
RUN update-ca-certificates && \
    apt-get autoremove -y && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*

# Set the working directory inside the container.
WORKDIR /project

# Configure bash-completion for the root user.
# This ensures that tab autocompletion works automatically when you exec into the container.
# For other users, you might need to add similar lines to their respective .bashrc files.
RUN echo 'if [ -f /etc/bash_completion ]; then . /etc/bash_completion; fi' >> /root/.bashrc

# Allow the user to set compiler defaults
ARG USE_CLANG
# if --build-arg USE_CLANG=1, set CC to 'clang' or set to null otherwise.
ENV CC=${USE_CLANG:+"clang"}
ENV CXX=${USE_CLANG:+"clang++"}
# if CC is null, set it to 'gcc' (or leave as is otherwise).
ENV CC=${CC:-"gcc"}
ENV CXX=${CXX:-"g++"}

CMD ["/bin/bash"]
