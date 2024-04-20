cmake_minimum_required(VERSION 3.8)
project(MaiOpencv)
find_package(OpenCV REQUIRED core highgui imgproc)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(client 
  Main.cpp
  App.cpp
  JSONSender.cpp
  Parameters.cpp
)

include_directories(${OpenCV_INCLUDE_DIRS})
#target_link_libraries(client ${OpenCV_LIBS})
target_include_directories(client PUBLIC ~/rapidjson/include)

include(FetchContent)
FetchContent_Declare(cpp-httplib
GIT_REPOSITORY https://github.com/yhirose/cpp-httplib
GIT_TAG v0.15.3 
)
FetchContent_Populate(cpp-httplib)
target_include_directories(client PUBLIC "${cpp-httplib_SOURCE_DIR}")



add_executable(server 
  RecogniseServer.cpp
  RecogniseServerMain.cpp
  FakeRecogniser.cpp
  OpencvRecogniser.cpp
  Table.cpp
  Parameters.cpp
  FakePrint.cpp
  JSONPrint.cpp
  Check.cpp
)
#target_include_directories(test_server PUBLIC ~/cpp-httplib/cpp-httplib)
target_link_libraries(server ${OpenCV_LIBS})
target_include_directories(server PUBLIC ~/rapidjson/include)
target_include_directories(server PUBLIC "${cpp-httplib_SOURCE_DIR}")



#[===[

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(
  hello_test
  MainTests.cpp
  OpencvRecogniser.cpp
  Table.cpp
  Parameters.cpp
)
target_link_libraries(hello_test ${OpenCV_LIBS})
target_link_libraries(
  hello_test
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(hello_test)
]===]