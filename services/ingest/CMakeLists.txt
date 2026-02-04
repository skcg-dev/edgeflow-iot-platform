# Ingest Service Build Configuration
add_executable(ingest_service
    src/main.cpp
    src/device_manager.cpp
    src/rest_server.cpp
)

target_include_directories(ingest_service PRIVATE
    ${CMAKE_SOURCE_DIR}/services/ingest/include
    ${CMAKE_SOURCE_DIR}/external
)

target_link_libraries(ingest_service PRIVATE
    Threads::Threads
)

find_package(Threads REQUIRED)
