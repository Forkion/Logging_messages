#Dockerfile
FROM ubuntu:24.04

RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential \
        g++ \
        make \
        libgtest-dev \
        libgmock-dev \
        lcov \
        valgrind \
        doxygen \
        graphviz \
        clang-format && rm -rf /var/lib/apt/lists/* && mkdir -p /app

WORKDIR /app

HEALTHCHECK NONE
