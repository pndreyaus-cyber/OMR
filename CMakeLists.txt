cmake_minimum_required(VERSION 3.8)
project(test_opencv)
find_package(OpenCV REQUIRED core highgui imgproc)

add_executable(test_opencv main.cpp App.cpp FakeRecogniser.cpp)

include_directories(${OpenCV_INCLUDE_DIRS})
target_link_libraries(test_opencv ${OpenCV_LIBS})