cmake_minimum_required(VERSION 3.10)
set(CMAKE_CUDA_COMPILER /usr/local/cuda-12.6/bin/nvcc)
project(demo)
enable_language(CUDA)
include_directorys(/usr/local/cuda-12.6/include)     # 引入cudatoolkit头文件，在cmake 3.16版本无效
include_directorys(${CMAKE_SOURCE_DIR}/include/cub)  # 引入自定义cub头文件
add_library(demo SHARED demo.cu)
