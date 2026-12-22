cmake_minimum_required(VERSION 3.12)
project(Engine)

set(ASSIMP_BUILD_ZLIB ON)
set(ASSIMP_BUILD_MINIZIP OFF)

add_subdirectory(${CMAKE_SOURCE_DIR}/lib/glfw)
add_subdirectory(${CMAKE_SOURCE_DIR}/lib/assimp)

target_compile_options(assimp PRIVATE -Wno-error=maybe-uninitialized -Wno-unused-but-set-variable)

file(GLOB C_SOURCES "${CMAKE_SOURCE_DIR}/src/*.c")
file(GLOB CXX_SOURCES "${CMAKE_SOURCE_DIR}/src/*.cpp")
add_executable(Engine ${C_SOURCES} ${CXX_SOURCES})

target_include_directories(Engine PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(Engine PRIVATE glfw assimp)


