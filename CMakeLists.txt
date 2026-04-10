# CMakeLists.txt --- CMake project settings
##############################################################################

# CMake minimum version
cmake_minimum_required(VERSION 3.10)

# project name and languages
project(AltKeyTest CXX RC)

# AltKeyTest.exe
add_executable(AltKeyTest WIN32 AltKeyTest.cpp AltKeyTest_res.rc)
target_compile_definitions(AltKeyTest PRIVATE UNICODE _UNICODE)
target_link_libraries(AltKeyTest comctl32)

##############################################################################
