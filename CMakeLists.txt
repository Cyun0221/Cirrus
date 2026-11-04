cmake_minimum_required(VERSION 3.16)
project(Cirrus VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
  add_compile_options(/W4 /permissive-)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(cirrus STATIC
  src/caps.cpp
  src/buffer.cpp
  src/element.cpp
  src/pipeline.cpp
  src/registry.cpp
  elements/testpattern.cpp
  elements/console_sink.cpp
)
target_include_directories(cirrus PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(cirrus-demo tools/demo.cpp)
target_link_libraries(cirrus-demo PRIVATE cirrus)

add_executable(cirrus-inspect tools/cirrus-inspect.cpp)
target_link_libraries(cirrus-inspect PRIVATE cirrus)

enable_testing()
add_executable(cirrus-tests tests/test_main.cpp)
target_link_libraries(cirrus-tests PRIVATE cirrus)
add_test(NAME cirrus-tests COMMAND cirrus-tests)
