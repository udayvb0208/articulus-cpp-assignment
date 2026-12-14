cmake_minimum_required(VERSION 3.10)
project(ArticulusAssignment CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Shared logic (no OpenGL needed)
add_library(geometry STATIC GridModel.cpp CircleRasterizer.cpp CircleFitter.cpp)
target_include_directories(geometry PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Console tests for the math (always built)
add_executable(tests tests.cpp)
target_link_libraries(tests geometry)
enable_testing()
add_test(NAME geometry_tests COMMAND tests)

# The two GLUT programs (built only when OpenGL + GLUT are found)
find_package(OpenGL)
find_package(GLUT)
if(OpenGL_FOUND AND GLUT_FOUND)
    add_executable(Problem1 Problem1_main.cpp)
    target_link_libraries(Problem1 geometry OpenGL::GL GLUT::GLUT)

    add_executable(Problem2 Problem2_main.cpp)
    target_link_libraries(Problem2 geometry OpenGL::GL GLUT::GLUT)
else()
    message(WARNING "OpenGL/GLUT not found - only the tests will be built.")
endif()
