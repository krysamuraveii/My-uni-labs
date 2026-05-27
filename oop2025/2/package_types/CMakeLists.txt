project(package_types_lib LANGUAGES CXX)

set(PACKAGE_TYPES_SOURCES
    application.cpp
    library.cpp
    meta.cpp
    non_meta.cpp
)

set(PACKAGE_TYPES_HEADERS
    application.hpp
    library.hpp
    meta.hpp
    non_meta.hpp
)

add_library(package_types_lib STATIC ${PACKAGE_TYPES_SOURCES})

target_link_libraries(package_types_lib
    PUBLIC
    package_lib
)

target_include_directories(package_types_lib
    PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../package>
    $<INSTALL_INTERFACE:include/package_types>
)

target_compile_features(package_types_lib PUBLIC cxx_std_20)

if(MSVC)
    target_compile_options(package_types_lib PRIVATE /W4)
else()
    target_compile_options(package_types_lib PRIVATE -Wall)
endif()

install(TARGETS package_types_lib
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(FILES ${PACKAGE_TYPES_HEADERS}
    DESTINATION include/package_types
)
