cmake_minimum_required(VERSION 3.26)

set(APP_NAME yor)

project(${APP_NAME} C CXX)

find_package(SDL3 REQUIRED)

add_executable(${APP_NAME}
  main.c
  colors.c
  models.c
  render.c
  utils.c
)

target_compile_options(${APP_NAME}
PRIVATE
    -Wall
    -Wextra
    -g
)

target_include_directories(${APP_NAME} PRIVATE .)

target_link_libraries(${APP_NAME} SDL3::SDL3)