cmake_minimum_required(VERSION 3.22)
project(akuji C)
# SDL2 e baixado pelo workflow para android/SDL (fora do git).
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../../../../android/SDL SDL_build)
add_library(main SHARED
    ../../../../source/main.c
    ../../../../source/motor.c
    ../../../../source/bgm.c)
target_compile_definitions(main PRIVATE AKUJI_TOUCH=1)
target_include_directories(main PRIVATE ../../../../source)
target_compile_options(main PRIVATE -O2 -Wall)
target_link_libraries(main SDL2 log android m)
