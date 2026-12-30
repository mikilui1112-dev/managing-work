cmake_minimum_required(VERSION 3.16)
project(HtmlConsoleEditor LANGUAGES CXX)

add_executable(html-editor src/main.cpp)

target_compile_features(html-editor PRIVATE cxx_std_17)

if(MSVC)
    target_compile_options(html-editor PRIVATE /W4)
else()
    target_compile_options(html-editor PRIVATE -Wall -Wextra -Wpedantic)
endif()
