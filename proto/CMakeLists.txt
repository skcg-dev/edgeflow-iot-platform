# Protocol Buffer definitions for EdgeFlow

add_library(edgeflow_proto
    sensor.proto
)

target_include_directories(edgeflow_proto PUBLIC
    ${CMAKE_CURRENT_BINARY_DIR}
)

# Generate protobuf sources
protobuf_generate(
    TARGET edgeflow_proto
    LANGUAGE cpp
    PROTOC_OUT_DIR ${CMAKE_CURRENT_BINARY_DIR}
)
