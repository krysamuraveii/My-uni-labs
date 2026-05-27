project(table_lib LANGUAGES CXX)

set(TABLE_HEADERS
    table.hpp
)

add_library(table_lib INTERFACE)

target_include_directories(table_lib
    INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include/table>
)

target_compile_features(table_lib INTERFACE cxx_std_20)

install(TARGETS table_lib
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(FILES ${TABLE_HEADERS}
    DESTINATION include/table
)
