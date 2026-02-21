cmake_minimum_required(VERSION 3.14)
project(pmstomper)

# Set C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    libremidi
    GIT_REPOSITORY https://github.com/celtera/libremidi.git
    GIT_TAG        v5.4.3
)

FetchContent_MakeAvailable(libremidi)

add_executable(pmstomper main.cpp)

target_link_libraries(pmstomper PRIVATE libremidi)
