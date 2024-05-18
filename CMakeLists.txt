cmake_minimum_required(VERSION 3.8)
project(MaiOpencv)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(OpenCV REQUIRED core highgui imgproc)
find_package(Qt5 COMPONENTS Core Quick Widgets REQUIRED)

add_executable(client 
  Main.cpp
  AppConsole.cpp
  AppGui.cpp
  AppQml.cpp
  JSONSender.cpp
  Parameters.cpp
  MainWindow.cpp
  Table.cpp
  MainWindow.h
  mainwindow.ui
  ToDoModel.cpp
  ToDoList.cpp
  qml.qrc
)

include_directories(${OpenCV_INCLUDE_DIRS})
#target_link_libraries(client ${OpenCV_LIBS})
target_include_directories(client PUBLIC ~/rapidjson/include)
target_link_libraries(client PRIVATE Qt5::Widgets Qt5::Core Qt5::Quick)

qt5_add_resources(QRC_SOURCES qml.qrc)

include(FetchContent)
FetchContent_Declare(cpp-httplib
GIT_REPOSITORY https://github.com/yhirose/cpp-httplib
GIT_TAG v0.15.3 
)
FetchContent_Populate(cpp-httplib)
target_include_directories(client PUBLIC "${cpp-httplib_SOURCE_DIR}")


add_executable(server 
  RecogniseServer.cpp
  MainServer.cpp
  FakeRecogniser.cpp
  OpencvRecogniser.cpp
  Table.cpp
  Parameters.cpp
  NormalPrint.cpp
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