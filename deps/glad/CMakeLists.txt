cmake_minimum_required(VERSION 3.10)

project(gl LANGUAGES C VERSION 4.6)

add_library(gl gl.c)

target_include_directories(gl PUBLIC ${PROJECT_SOURCE_DIR}/include/)
