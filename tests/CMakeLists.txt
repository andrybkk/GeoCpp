set(MOCK_SOURCES
    mocks/mock_http_client.cpp
)

add_executable(test_cache
    test_cache.cpp
    ${MOCK_SOURCES}
    ${CMAKE_SOURCE_DIR}/tools/tools.cpp
    ${CMAKE_SOURCE_DIR}/routes_cache/routes_cache.cpp
)

target_link_libraries(test_cache
    PRIVATE
    cpr::cpr
    nlohmann_json::nlohmann_json
    GTest::gtest_main
    GTest::gmock
)

target_include_directories(test_cache PRIVATE ${CMAKE_SOURCE_DIR})
target_compile_definitions(test_cache PRIVATE TEST_MODE)

add_executable(test_parse
    test_parse.cpp
    ${MOCK_SOURCES}
    ${CMAKE_SOURCE_DIR}/tools/tools.cpp
    ${CMAKE_SOURCE_DIR}/parse/parse.cpp
    ${CMAKE_SOURCE_DIR}/routes_cache/routes_cache.cpp
)

target_link_libraries(test_parse
    PRIVATE
    cpr::cpr
    nlohmann_json::nlohmann_json
    GTest::gtest_main
    GTest::gmock
)

target_include_directories(test_parse PRIVATE ${CMAKE_SOURCE_DIR})
target_compile_definitions(test_parse PRIVATE TEST_MODE)

add_executable(test_api
    test_api.cpp
    ${MOCK_SOURCES}
    ${CMAKE_SOURCE_DIR}/tools/tools.cpp
    ${CMAKE_SOURCE_DIR}/parse/parse.cpp
    ${CMAKE_SOURCE_DIR}/routes_cache/routes_cache.cpp
    ${CMAKE_SOURCE_DIR}/cities_codes_cache/cities_codes_cache.cpp
)

target_link_libraries(test_api
    PRIVATE
    cpr::cpr
    nlohmann_json::nlohmann_json
    GTest::gtest_main
    GTest::gmock
)

target_include_directories(test_api PRIVATE ${CMAKE_SOURCE_DIR})
target_compile_definitions(test_api PRIVATE TEST_MODE)

include(GoogleTest)
gtest_discover_tests(test_cache)
gtest_discover_tests(test_parse)
gtest_discover_tests(test_api)