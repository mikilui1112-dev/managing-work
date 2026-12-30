cmake_minimum_required(VERSION 3.16)
project(HtmlDesktopEditor LANGUAGES CXX)

if(NOT WIN32)
    message(FATAL_ERROR "The C++ HTML editor uses the native Windows API.")
endif()

add_executable(html-editor WIN32 src/main.cpp)

target_compile_features(html-editor PRIVATE cxx_std_17)
target_link_libraries(html-editor PRIVATE comdlg32)

if(MSVC)
    target_compile_options(html-editor PRIVATE /W4)
else()
    target_compile_options(html-editor PRIVATE -Wall -Wextra -Wpedantic)
endif()
