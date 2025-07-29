FROM ubuntu:latest
LABEL maintainer="Alexander Fuller <alex.fuller1@gmail.com>"
LABEL description="Ubuntu environment for C++ programming"

RUN apt-get update -qq
RUN apt-get upgrade -y -qq
RUN apt-get install -y -qq --no-install-recommends \
    build-essential \
    ca-certificates \
    clang \
    clang-format \
    clang-tidy \
    clang-tools \
    clangd \
    cmake \
    # cppcheck \
    # cuda-toolkit-XX \
    # curl \
    # doxygen \
    # doxygen-doc \
    g++ \
    gcc \
    gdb \
    git \
    # iwyu \
    # less \
    # libboost-all-dev \
    # lld \
    # lldb \
    # llvm \
    # llvm-dev \
    make \
    ninja-build \
    # python3 \
    # python3-pip \
    # rsync \
    # valgrind \
    wget
    # zip

RUN update-ca-certificates
RUN apt-get autoremove -y && apt-get clean && rm -rf /var/lib/apt/lists/*

# Set the working directory inside the container.
WORKDIR /project

# Configure bash-completion for the root user.
# This ensures that tab autocompletion works automatically when you exec into the container.
# For other users, you might need to add similar lines to their respective .bashrc files.
RUN echo 'if [ -f /etc/bash_completion ]; then . /etc/bash_completion; fi' >> /root/.bashrc

CMD ["/bin/bash"]