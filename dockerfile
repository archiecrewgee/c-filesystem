FROM ubuntu

# set as no user interface (pure terminal interaction)
ENV DEBIAN_FRONTEND=non-interactive

# install essential packages
RUN \
    apt update -y && apt upgrade -y && apt install -y \
# Basic tools
    wget \
    python3 \
    python-is-python3 \
# Build tools
    cmake \ 
    ninja-build \
    build-essential \
    gdb \
    valgrind \
# Compilers [note that GCC is included with the base Ubuntu release so does not need to be added here]
    g++ \
    gcc-arm-none-eabi 

# set working directory to top level of linux 
RUN mkdir /code
WORKDIR /code

# set commands to run from bash
CMD "/bin/bash"