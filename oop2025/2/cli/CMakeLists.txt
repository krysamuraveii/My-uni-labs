project(cli_lib LANGUAGES CXX)

set(CLI_SOURCES
    cli.cpp
)

set(CLI_HEADERS
    cli.hpp
)

add_library(cli_lib STATIC ${CLI_SOURCES})

target_link_libraries(cli_lib
    PUBLIC
    manager_lib
    package_lib
    package_types_lib
    table_lib
)

target_include_directories(cli_lib
    PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../manager>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../package>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../package_types>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../table>
)

target_compile_features(cli_lib PUBLIC cxx_std_20)

if(MSVC)
    target_compile_options(cli_lib PRIVATE /W4)
else()
    target_compile_options(cli_lib PRIVATE -Wall)
endif()

if(WIN32)
    target_compile_definitions(cli_lib PRIVATE CLEAR_SCREEN="cls")
else()
    target_compile_definitions(cli_lib PRIVATE CLEAR_SCREEN="clear")
endif()

install(TARGETS cli_lib
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(FILES ${CLI_HEADERS}
    DESTINATION include/cli
)
