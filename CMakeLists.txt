cmake_minimum_required(VERSION 3.12)
project(Engine)

add_subdirectory(./lib/glfw)
add_subdirectory(./lib/assimp)

file(GLOB SOURCES "src/*.cpp")
add_executable(Engine ${SOURCES})

target_link_libraries(Engine PRIVATE include)
target_link_libraries(Engine PRIVATE glfw assimp)


