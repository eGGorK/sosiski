cmake_minimum_required(VERSION 3.10)
project(FibonacciHeap)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(FibonacciHeap  src/main.cpp 
                              include/FibonacciHeap.cpp 
                              include/FibonacciHeap.h
                              include/LinkedList.cpp
                              include/LinkedList.h)
