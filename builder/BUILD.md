This Dockerfile can be used to build the native shared library. It is meant to be
edited as needed to target Libav versions other than 6.1.1 (e.g. Ubuntu 26.04 ships Libav 8.1.2).

To build the artifact, from the project's root run:
```sh
docker build -f .\builder\Dockerfile -t xcoder-builder .
# This will output libxcoder-opus.so in src/main/resources/native/linux-x86-64
docker run --rm -v ./src/main/resources/native/linux-x86-64:/build xcoder-builder
```
