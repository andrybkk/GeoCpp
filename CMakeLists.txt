cmake_minimum_required(VERSION 3.12)

project(
    labwork7
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)

include(FetchContent)
FetchContent_Declare(cpr 
    GIT_REPOSITORY https://github.com/libcpr/cpr.git
    GIT_TAG 1.11.0
)
FetchContent_MakeAvailable(cpr)

set(SOURCES
    main.cpp
    tools.cpp
    cities_codes_cache.cpp
    parse.cpp
    routes_cache.cpp
)

add_executable(run ${SOURCES})

target_link_libraries(run PRIVATE cpr::cpr)

# nlohmann/json
FetchContent_Declare(json
    URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)
FetchContent_MakeAvailable(json)
target_link_libraries(run PRIVATE nlohmann_json::nlohmann_json)


include(tests/coverage.cmake)
