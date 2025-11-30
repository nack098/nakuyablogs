cmake_minimum_required(VERSION 3.16)
project(nakuya_blogs LANGUAGES C CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_C_FLAGS_DEBUG "/Zi")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include (FetchContent)

FetchContent_Declare(
    webview
    GIT_REPOSITORY https://github.com/webview/webview
    GIT_TAG 0.12.0)
FetchContent_MakeAvailable(webview)

FetchContent_Declare(
    md4c
    GIT_REPOSITORY https://github.com/mity/md4c
    GIT_TAG release-0.5.2
)
FetchContent_MakeAvailable(md4c)

include_directories(include)

add_subdirectory(src)
