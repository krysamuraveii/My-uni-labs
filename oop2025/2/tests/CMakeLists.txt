project(package_manager_tests LANGUAGES CXX)

set(TEST_SOURCES tests.cpp)

add_executable(package_manager_tests tests.cpp)

target_link_libraries(package_manager_tests
    PRIVATE
    package_lib
    package_types_lib
    table_lib
    manager_lib
    cli_lib
)

target_include_directories(package_manager_tests
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/../package
    ${CMAKE_CURRENT_SOURCE_DIR}/../package_types
    ${CMAKE_CURRENT_SOURCE_DIR}/../table
    ${CMAKE_CURRENT_SOURCE_DIR}/../manager
    ${CMAKE_CURRENT_SOURCE_DIR}/../cli
)

if(MSVC)
    target_compile_options(package_manager_tests PRIVATE /W4)
else()
    target_compile_options(package_manager_tests PRIVATE 
        -Wall
        -Wextra
        -Wpedantic
        -Wno-unused-parameter
    )
endif()
