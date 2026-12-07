cmake_minimum_required(VERSION 3.24)
project(day_7_part_2 CXX)

set(CMAKE_CXX_STANDARD 17)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

include(FetchContent)
fetchcontent_declare(eigen
    URL https://gitlab.com/libeigen/eigen/-/archive/3.4.0/eigen-3.4.0.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    SOURCE_SUBDIR none
)
fetchcontent_makeavailable(eigen)

add_executable(day_7_part_2 src/main.cpp)
target_include_directories(day_7_part_2 SYSTEM PRIVATE ${eigen_SOURCE_DIR})
