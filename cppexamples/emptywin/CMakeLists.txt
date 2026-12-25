cmake_minimum_required(VERSION 3.10)

project(emptywin LANGUAGES CXX VERSION 0.1.0)

add_executable(${PROJECT_NAME} loader.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE surv)
