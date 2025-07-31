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

# Add GNU Compiler Collection
ARG GCC_VER="14"
RUN add-apt-repository -y ppa:ubuntu-toolchain-r/test
RUN apt-get install -y --no-install-recommends \
    g++-${GCC_VER} \
    gcc-${GCC_VER} \
    gdb


RUN update-ca-certificates
RUN apt-get autoremove -y && apt-get clean && rm -rf /var/lib/apt/lists/*

# Set the working directory inside the container.
WORKDIR /project

# Configure bash-completion for the root user.
# This ensures that tab autocompletion works automatically when you exec into the container.
# For other users, you might need to add similar lines to their respective .bashrc files.
RUN echo 'if [ -f /etc/bash_completion ]; then . /etc/bash_completion; fi' >> /root/.bashrc

CMD ["/bin/bash"]