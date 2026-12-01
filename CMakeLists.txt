cmake_minimum_required(VERSION 3.15)
project(Math)

set(TOOLCHAIN_ROOT "/run/media/dominik-richter/DEV_LINUX/Toolchains")
set(LLVM_ROOT "${TOOLCHAIN_ROOT}/LLVM/AMD64")
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCE_FILES 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
add_executable(Math ${SOURCE_FILES})

target_include_directories(Math PRIVATE 
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${LLVM_ROOT}/include"
)
