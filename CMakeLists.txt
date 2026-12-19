cmake_minimum_required(VERSION 3.16)

project(opencv_tutorial_1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(opencv_tutorial_1 008_Negative_transformation_opencv.cpp)
target_link_libraries(opencv_tutorial_1 PRIVATE ${OpenCV_LIBS})



include(GNUInstallDirs)
install(TARGETS opencv_tutorial_1
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
