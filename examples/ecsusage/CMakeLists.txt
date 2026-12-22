cmake_minimum_required(VERSION 3.10)

project(ecsusage LANGUAGES C VERSION 0.1.0)

add_executable(${PROJECT_NAME} loader.c mainmenu.c)
target_link_libraries(${PROJECT_NAME} PRIVATE surv)
