cmake_minimum_required(VERSION 3.15)
project(QISimulator)
#project(QuantInfraSimulator)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include headers
include_directories(include)

# Source files
file(GLOB SOURCES
    src/*.cpp
)

add_executable(QISimulator ${SOURCES})

