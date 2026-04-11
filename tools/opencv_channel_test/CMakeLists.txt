cmake_minimum_required(VERSION 3.10)
project(opencv_channel_test)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(opencv_channel_test main.cpp)
target_link_libraries(opencv_channel_test PRIVATE ${OpenCV_LIBS})
