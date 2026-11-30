cmake_minimum_required(VERSION 3.20)

project(UdpEcho LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(UdpEcho
    src/main.cpp
    src/server/server.cpp
    src/client/client.cpp
)

target_link_libraries(UdpEcho PRIVATE ws2_32)