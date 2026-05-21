cmake_minimum_required(VERSION 3.20)
project(gRPC_demo_client LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Protobuf CONFIG QUIET)
if(NOT Protobuf_FOUND)
  find_package(Protobuf REQUIRED)
endif()

find_package(gRPC CONFIG QUIET)
if(NOT gRPC_FOUND)
  find_package(gRPC REQUIRED)
endif()

if(TARGET protobuf::protoc)
  set(PROTOC_EXECUTABLE protobuf::protoc)
elseif(DEFINED Protobuf_PROTOC_EXECUTABLE)
  set(PROTOC_EXECUTABLE ${Protobuf_PROTOC_EXECUTABLE})
else()
  message(FATAL_ERROR "Could not determine protoc executable")
endif()

if(TARGET gRPC::grpc_cpp_plugin)
  set(GRPC_CPP_PLUGIN $<TARGET_FILE:gRPC::grpc_cpp_plugin>)
elseif(DEFINED gRPC_CPP_PLUGIN_EXECUTABLE)
  set(GRPC_CPP_PLUGIN ${gRPC_CPP_PLUGIN_EXECUTABLE})
else()
  message(FATAL_ERROR "Could not determine grpc_cpp_plugin executable")
endif()

set(PROTO_FILE ${CMAKE_CURRENT_SOURCE_DIR}/proto/sum.proto)
set(GENERATED_DIR ${CMAKE_CURRENT_BINARY_DIR}/generated)
file(MAKE_DIRECTORY ${GENERATED_DIR})

set(GENERATED_PROTO_SRC ${GENERATED_DIR}/sum.pb.cc)
set(GENERATED_PROTO_HDR ${GENERATED_DIR}/sum.pb.h)
set(GENERATED_GRPC_SRC ${GENERATED_DIR}/sum.grpc.pb.cc)
set(GENERATED_GRPC_HDR ${GENERATED_DIR}/sum.grpc.pb.h)

add_custom_command(
  OUTPUT ${GENERATED_PROTO_SRC} ${GENERATED_PROTO_HDR} ${GENERATED_GRPC_SRC} ${GENERATED_GRPC_HDR}
  COMMAND ${PROTOC_EXECUTABLE}
  ARGS
    --proto_path=${CMAKE_CURRENT_SOURCE_DIR}/proto
    --cpp_out=${GENERATED_DIR}
    --grpc_out=${GENERATED_DIR}
    --plugin=protoc-gen-grpc=${GRPC_CPP_PLUGIN}
    ${PROTO_FILE}
  DEPENDS ${PROTO_FILE}
  COMMENT "Generating C++ protocol and gRPC sources (client)"
  VERBATIM
)

add_library(sum_proto_client
  ${GENERATED_PROTO_SRC}
  ${GENERATED_GRPC_SRC}
)

target_include_directories(sum_proto_client PUBLIC ${GENERATED_DIR})

target_link_libraries(sum_proto_client
  PUBLIC
    protobuf::libprotobuf
    gRPC::grpc++
)

add_executable(gRPC-demo-client src/client_main.cpp)
target_link_libraries(gRPC-demo-client PRIVATE sum_proto_client)
