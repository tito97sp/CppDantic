FROM ubuntu:26.04

RUN apt update && apt install -y \
    build-essential \
    gcc-16 \
    g++-16 \
    cmake \
    ninja-build \
    git \
    nlohmann-json3-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace

CMD ["bash"]