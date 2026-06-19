cmake_minimum_required(VERSION 3.15)
project(PITZ)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Release)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3")

# miracle
set(OSMIUM_INCLUDE_DIR_MC "$ENV{HOME}/.local/include")
# student
set(OSMIUM_INCLUDE_DIR_ST "/mnt/storage/users/z1202163/.local/include")


include_directories("/opt/homebrew/include")
include_directories(include)
link_directories("/opt/homebrew/lib")

file(GLOB SOURCES "src/*cpp")
add_executable(pitz ${SOURCES})

target_link_libraries(pitz PRIVATE expat z bz2)
target_include_directories(pitz PRIVATE ${OSMIUM_INCLUDE_DIR_ST})
target_include_directories(pitz PRIVATE ${OSMIUM_INCLUDE_DIR_MC})