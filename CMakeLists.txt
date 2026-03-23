cmake_minimum_required(VERSION 3.12)

project(labwork7 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)

include(FetchContent)
FetchContent_Declare(cpr 
    GIT_REPOSITORY https://github.com/libcpr/cpr.git
    GIT_TAG 1.11.0
)
FetchContent_MakeAvailable(cpr)

FetchContent_Declare(json
    URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)
FetchContent_MakeAvailable(json)


include_directories(${CMAKE_CURRENT_SOURCE_DIR})

set(SOURCES
    main.cpp
    tools/tools.cpp
    cities_codes_cache/cities_codes_cache.cpp
    parse/parse.cpp
    routes_cache/routes_cache.cpp
)

add_executable(run ${SOURCES})

target_link_libraries(run PRIVATE cpr::cpr nlohmann_json::nlohmann_json)

#tests
enable_testing()

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)
FetchContent_MakeAvailable(googletest)

add_subdirectory(tests)

include(tests/coverage.cmake)
