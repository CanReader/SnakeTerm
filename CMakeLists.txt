cmake_minimum_required(VERSION 3.16)
project(snake VERSION 1.0 LANGUAGES CXX)

include(GNUInstallDirs)

option(BUILD_TESTING "Enable building of tests" ON)
option(ENABLE_CLANG_TIDY "Enable clang-tidy on targets if available" OFF)
option(ENABLE_SANITIZERS "Enable Address/Undefined sanitizers for debug builds" OFF)

set(CMAKE_CXX_STANDARD 17 CACHE STRING "C++ standard to use")
set(CMAKE_POSITION_INDEPENDENT_CODE OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Try to use ccache if available
find_program(CCACHE_PROGRAM ccache)
if(CCACHE_PROGRAM)
  message(STATUS "ccache found: ${CCACHE_PROGRAM}; enabling as compiler launcher")
  set(CMAKE_C_COMPILER_LAUNCHER "${CCACHE_PROGRAM}" CACHE STRING "")
  set(CMAKE_CXX_COMPILER_LAUNCHER "${CCACHE_PROGRAM}" CACHE STRING "")
endif()

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Choose the type of build." FORCE)
endif()

# Source files (explicit list for clarity)
set(SNAKE_SOURCES
  src/main.cpp
  src/snake.cpp
  src/input.cpp
  src/snake_map.cpp
  src/runtime_config.cpp
)

set(SNAKE_HEADERS
  include/snake.h
  include/snake_map.h
  include/input.h
  include/macros.h
  include/runtime_config.h
)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/include/config.h.in ${CMAKE_CURRENT_BINARY_DIR}/config.h @ONLY)

add_executable(snake ${SNAKE_SOURCES} ${SNAKE_HEADERS})

target_include_directories(snake
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_BINARY_DIR}  # for generated config.h
)

# Compiler warnings and sane defaults
if(MSVC)
  target_compile_options(snake PRIVATE /W4 /permissive-)
else()
  target_compile_options(snake PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
  # prefer native arch optimizations in Release
  if(CMAKE_BUILD_TYPE STREQUAL "Release")
    target_compile_options(snake PRIVATE -march=native)
  endif()
endif()

find_package(Threads REQUIRED)
target_link_libraries(snake PRIVATE Threads::Threads)

if(ENABLE_CLANG_TIDY)
  find_program(CLANG_TIDY_EXE NAMES clang-tidy)
  if(CLANG_TIDY_EXE)
    message(STATUS "clang-tidy found: ${CLANG_TIDY_EXE}")
    set_target_properties(snake PROPERTIES CXX_CLANG_TIDY "${CLANG_TIDY_EXE}")
  else()
    message(WARNING "clang-tidy requested but not found")
  endif()
endif()

if(ENABLE_SANITIZERS AND (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang"))
  if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    message(STATUS "Enabling ASAN/UBSAN for debug build")
    target_compile_options(snake PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer -g)
    target_link_options(snake PRIVATE -fsanitize=address,undefined)
  else()
    message(WARNING "Sanitizers enabled but build type is not Debug; skipping sanitizer flags")
  endif()
endif()

# Provide a simple 'run' target
add_custom_target(run
  COMMAND $<TARGET_FILE:snake>
  DEPENDS snake
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
  COMMENT "Builds and runs the snake executable"
)

if(BUILD_TESTING)
  enable_testing()
  # A minimal smoke test: make sure the executable runs and returns 0 quickly
  add_test(NAME snake_smoke COMMAND $<TARGET_FILE:snake>)
  set_tests_properties(snake_smoke PROPERTIES TIMEOUT 5)
endif()

# Install rules
install(TARGETS snake
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(FILES ${SNAKE_HEADERS}
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/snake
)

# Export config and CPack packaging
include(CPack)
set(CPACK_PACKAGE_NAME "snake")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_GENERATOR "TGZ;ZIP")

message(STATUS "Project: ${PROJECT_NAME} v${PROJECT_VERSION}")

## Useful developer targets and info
add_custom_target(info
  COMMAND ${CMAKE_COMMAND} -E echo "Project: ${PROJECT_NAME} v${PROJECT_VERSION}"
  COMMENT "Print basic project info"
)

export(TARGETS snake FILE ${CMAKE_CURRENT_BINARY_DIR}/snake-targets.cmake)

# Provide a helpful summary at configure time
message(STATUS "-- Configuration summary --")
message(STATUS "Source dir: ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "Binary dir: ${CMAKE_CURRENT_BINARY_DIR}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Threads: ${CMAKE_THREAD_LIBS_INIT}")
