cmake_minimum_required(VERSION 3.10.0)
project(CourseScheduler VERSION 0.1.0 LANGUAGES C CXX)

add_executable(CourseScheduler csv.cpp input.cpp main.cpp scheduler.cpp)

