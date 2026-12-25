cmake_minimum_required(VERSION 3.10)

project(triangletest LANGUAGES CXX VERSION 1.0.0)


add_shaders(tritest_shaders
    triangle.fragment.glsl 
    triangle.vertex.glsl
)

add_executable(triangletest "loader.cpp")
target_link_libraries(triangletest PRIVATE tritest_shaders surv)

add_custom_command(TARGET triangletest POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/assets/testpic.png"
        "$<TARGET_FILE_DIR:triangletest>"
)
