project(manager_lib LANGUAGES CXX)

set(MANAGER_SOURCES
    manager.cpp
)

set(MANAGER_HEADERS
    manager.hpp
)

add_library(manager_lib STATIC ${MANAGER_SOURCES})

target_link_libraries(manager_lib
    PUBLIC
    package_lib
    package_types_lib
    table_lib
)

find_package(Threads REQUIRED)
target_link_libraries(manager_lib PUBLIC Threads::Threads)

target_include_directories(manager_lib
    PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../package>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../package_types>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../table>
)

target_compile_features(manager_lib PUBLIC cxx_std_20)

if(MSVC)
    target_compile_options(manager_lib PRIVATE /W4)
else()
    target_compile_options(manager_lib PRIVATE -Wall -Wno-unused-parameter)
endif()

install(TARGETS manager_lib
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(FILES ${MANAGER_HEADERS}
    DESTINATION include/manager
)
