cmake_minimum_required(VERSION 3.12)
project(Engine)

add_subdirectory(${CMAKE_SOURCE_DIR}/lib/glfw)
add_subdirectory(${CMAKE_SOURCE_DIR}/lib/assimp)

file(GLOB C_SOURCES "${CMAKE_SOURCE_DIR}/src/*.cpp")
file(GLOB CXX_SOURCES "${CMAKE_SOURCE_DIR}/src/*.cpp")
add_executable(Engine ${C_SOURCES} ${CXX_SOURCES})

target_include_directories(Engine PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(Engine PRIVATE glfw assimp)


