cmake_minimum_required(VERSION 3.20)

project(ddos LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


if(POLICY CMP0167)
    cmake_policy(SET CMP0167 OLD)
endif()

find_package(Boost REQUIRED COMPONENTS program_options)

file(GLOB_RECURSE LIB_SOURCES CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/src/*.cpp")

list(FILTER LIB_SOURCES EXCLUDE REGEX ".*main\\.cpp$")

add_library(${PROJECT_NAME}_lib STATIC ${LIB_SOURCES})

target_include_directories(${PROJECT_NAME}_lib PUBLIC
        "${PROJECT_SOURCE_DIR}/src"
)

target_link_libraries(${PROJECT_NAME}_lib PUBLIC
        Boost::headers
        Boost::program_options
)

if(WIN32)
    target_link_libraries(${PROJECT_NAME}_lib PRIVATE ws2_32)
endif()

add_executable(${PROJECT_NAME} src/main.cpp
        src/dns/DnsCodec.cpp
        src/dns/DnsCodec.h)

target_link_libraries(${PROJECT_NAME} PRIVATE ${PROJECT_NAME}_lib)

enable_testing()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
    add_subdirectory(tests)
endif()