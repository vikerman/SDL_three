cmake_minimum_required(VERSION 3.16)
project(SDL_three VERSION 0.0.1)

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

set(LIB_SRCS
	src/core/event_dispatcher.cpp
)

set(LIB_TEST_SRCS
	src/core/event_dispatcher_test.cpp
)

# This assumes the SDL source is available in vendored/SDL
add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

# Catch2 is used for tests only
add_subdirectory(vendored/Catch2 EXCLUDE_FROM_ALL)

# Unit tests for SDL_three
add_executable(tests
	${LIB_TEST_SRCS}
	${LIB_SRCS}
)
target_link_libraries(tests PRIVATE 
	Catch2::Catch2WithMain
	SDL3::SDL3
)


include(CTest)
include(Catch)
enable_testing()
catch_discover_tests(tests)

# Sample executable
add_executable(three-sample
	src/main.cpp
	${LIB_SRCS}
)
target_link_libraries(three-sample PRIVATE SDL3::SDL3)


