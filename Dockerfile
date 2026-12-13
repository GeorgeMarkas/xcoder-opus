FROM ubuntu:24.04

RUN apt-get update  && apt-get install -y \
    git \
    build-essential \
    openjdk-21-jdk-headless \
    libavcodec-dev \
    libavformat-dev \
    libavutil-dev \
    libswresample-dev \
&& apt-get clean

WORKDIR /xcoder-opus

COPY src ./src
COPY Makefile ./
RUN make -j$(nproc)

ENTRYPOINT ["cp", "/xcoder-opus/build/libxcoder-opus.so", "/build"]