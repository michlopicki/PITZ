cmake_minimum_required(VERSION 3.15)
project(PITZ)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories("/opt/homebrew/include")
include_directories(include)
link_directories("/opt/homebrew/lib")

file(GLOB SOURCES "src/*cpp")
add_executable(pitz ${SOURCES})

target_link_libraries(pitz PRIVATE expat z bz2)