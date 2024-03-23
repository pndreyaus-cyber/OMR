cmake_minimum_required(VERSION 3.8)
project(test_opencv)
find_package(OpenCV REQUIRED core highgui imgproc)

add_executable(test_client main.cpp App.cpp FakeRecogniser.cpp JSONSender.cpp)

include_directories(${OpenCV_INCLUDE_DIRS})
target_link_libraries(test_client ${OpenCV_LIBS})
#target_include_directories(${PROJECT_NAME} PUBLIC "${rapidjson_SOURCE_DIR}")
target_include_directories(test_client PUBLIC ~/rapidjson/include)
#target_include_directories(test_client PUBLIC ~/cpp-httplib/cpp-httplib)

include(FetchContent)
FetchContent_Declare(cpp-httplib
GIT_REPOSITORY https://github.com/yhirose/cpp-httplib
GIT_TAG v0.15.3 
)
FetchContent_Populate(cpp-httplib)
target_include_directories(test_client PUBLIC "${cpp-httplib_SOURCE_DIR}")


#include_directories("~/rapidjson/include/rapidjson/")

add_executable(test_server server.cpp)
target_include_directories(test_server PUBLIC ~/cpp-httplib/cpp-httplib)