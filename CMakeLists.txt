cmake_minimum_required(VERSION 3.15)
project(ascii-cam)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(OpenCV_DIR "D:/libs/opencv-mingw")

find_package(OpenCV REQUIRED)

include_directories(include)
include_directories(${OpenCV_INCLUDE_DIRS})

file(GLOB SOURCES "src/*.cpp")

add_executable(ascii-cam main.cpp ${SOURCES})

target_link_libraries(ascii-cam ${OpenCV_LIBS})