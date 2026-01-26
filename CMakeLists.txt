cmake_minimum_required(VERSION 3.29)
project(ddos LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Fix for CMP0167 ---
# Suppress warning about FindBoost being removed in CMake 3.30+
if(POLICY CMP0167)
    cmake_policy(SET CMP0167 OLD)
endif()

# --- 1. Find Boost ---
find_package(Boost REQUIRED COMPONENTS program_options)

file(GLOB_RECURSE LIB_SOURCES CONFIGURE_DEPENDS
        "${PROJECT_SOURCE_DIR}/src/*.cpp"
        "${PROJECT_SOURCE_DIR}/src/*.hpp"
        "${PROJECT_SOURCE_DIR}/src/ntp/*.hpp"
)
# Filter out main.cpp from the library source list so it doesn't get compiled twice
list(FILTER LIB_SOURCES EXCLUDE REGEX ".*main\\.cpp$")

add_library(${PROJECT_NAME}_lib STATIC ${LIB_SOURCES})

target_include_directories(${PROJECT_NAME}_lib PUBLIC
        "${PROJECT_SOURCE_DIR}/src"
)

# --- 2. Link Boost ---
target_link_libraries(${PROJECT_NAME}_lib PUBLIC
        Boost::headers
        Boost::program_options
)

add_executable(${PROJECT_NAME} src/main.cpp
        src/ntp/dummy.cpp)

target_link_libraries(${PROJECT_NAME} PRIVATE ${PROJECT_NAME}_lib)

enable_testing()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
    add_subdirectory(tests)
endif()