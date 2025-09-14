cmake_minimum_required(VERSION 3.15)
project(NeuralNet CXX)

# C++ Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directory
include_directories(include)

# Alle Source-Dateien sammeln
file(GLOB SOURCES src/*.cpp)

# Executable bauen
add_executable(neuralnet ${SOURCES})
