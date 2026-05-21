# gRPC Demo (C++/CMake/GCC)

This workspace contains two standalone command-line C++ projects:

- `gRPC-demo-server`: runs a gRPC server that streams `SumProblem` messages.
- `gRPC-demo-client`: subscribes to `SumProblem`, computes each sum, and sends back a `SumAnswer` response.

## Prerequisites

Install CMake, GCC/G++, Protobuf, and gRPC C++ development packages.

Typical Ubuntu/Debian packages (names may vary by distro):

```bash
sudo apt update
sudo apt install -y build-essential cmake protobuf-compiler libprotobuf-dev libgrpc++-dev protobuf-compiler-grpc
```

## Build (Standalone)

Build the server project:

```bash
cmake -S gRPC-demo-server -B gRPC-demo-server/build -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++
cmake --build gRPC-demo-server/build -j
```

Build the client project:

```bash
cmake -S gRPC-demo-client -B gRPC-demo-client/build -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++
cmake --build gRPC-demo-client/build -j
```

Optional wrapper build from workspace root:

```bash
cmake -S . -B build -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++
cmake --build build -j
```

## Run

In terminal 1:

```bash
./gRPC-demo-server/build/gRPC-demo-server 0.0.0.0:50051
```

In terminal 2:

```bash
./gRPC-demo-client/build/gRPC-demo-client 127.0.0.1:50051 my-client
```

## Proto Contract

Each project has its own local schema file:

- `gRPC-demo-server/proto/sum.proto`
- `gRPC-demo-client/proto/sum.proto`
