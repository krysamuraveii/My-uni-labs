project(package_lib LANGUAGES CXX)

set(PACKAGE_SOURCES
    package.cpp
)

set(PACKAGE_HEADERS
    package.hpp
)

add_library(package_lib STATIC ${PACKAGE_SOURCES})

set_target_properties(package_lib PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION 1
)

target_include_directories(package_lib
    PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include/package>
)

target_compile_features(package_lib PUBLIC cxx_std_20)

if(MSVC)
    target_compile_options(package_lib PRIVATE /W4)
else()
    target_compile_options(package_lib PRIVATE -Wall -Wextra)
endif()

install(TARGETS package_lib
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(FILES ${PACKAGE_HEADERS}
    DESTINATION include/package
)
