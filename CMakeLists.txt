cmake_minimum_required(VERSION 3.22)
project(crossc VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(LIB_SOURCES
    src/net/socket.c
)

add_library(crossc STATIC ${LIB_SOURCES})
target_include_directories(crossc PUBLIC include)

if (WIN32)
    target_link_libraries(crossc PRIVATE ws2_32)
endif()

add_subdirectory(examples)
