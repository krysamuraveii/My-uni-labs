cmake_minimum_required(VERSION 3.10)
project(PackageManager)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(ALL_SOURCES
	package/package.cpp
	package_types/application.cpp
	package_types/library.cpp
	package_types/meta.cpp
	package_types/non_meta.cpp
	table/table.hpp
	manager/manager.cpp
	cli/cli.cpp
	main.cpp
)


add_executable(package_manager ${ALL_SOURCES})

target_include_directories(package_manager
	PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}
)

find_package(Threads REQUIRED)
target_link_libraries(package_manager PRIVATE Threads::Threads)

if(MSVC)
	target_compile_options(package_manager PRIVATE /W4)
else()
	target_compile_options(package_manager PRIVATE -Wall -Wextra)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/tests.cpp")
	find_package(Catch2 QUIET)
	if(NOT Catch2_FOUND)  
		find_path(CATCH_INCLUDE_DIR catch2/catch.hpp 
			PATHS 
			/usr/include 
			/usr/local/include 
			/opt/homebrew/include
			PATH_SUFFIXES catch2
		)
		if(CATCH_INCLUDE_DIR)
			message(STATUS "Catch2 найдена в ${CATCH_INCLUDE_DIR}")
			set(CATCH2_INCLUDE_DIRS ${CATCH_INCLUDE_DIR})
		else()
			if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/catch.hpp")
				message(STATUS "Используем catch.hpp из папки tests")
				set(CATCH2_INCLUDE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/tests")
			else()
				message(STATUS "Скачиваем catch.hpp...")
				file(DOWNLOAD 
					"https://github.com/catchorg/Catch2/releases/download/v3.5.3/catch.hpp"
					"${CMAKE_CURRENT_SOURCE_DIR}/tests/catch.hpp"
				STATUS DOWNLOAD_STATUS
				)
				list(GET DOWNLOAD_STATUS 0 STATUS_CODE)
				if(STATUS_CODE EQUAL 0)
					message(STATUS "catch.hpp успешно скачан")
					set(CATCH2_INCLUDE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/tests")
				else()
					message(WARNING "Не удалось скачать catch.hpp. Тесты не будут собраны.")
					return()
				endif()
			endif()
		endif()
	else()
		message(STATUS "Catch2 найдена через find_package")
	endif()
	add_executable(package_manager_tests
		package/package.cpp
		package_types/application.cpp
		package_types/library.cpp
		package_types/meta.cpp
		package_types/non_meta.cpp
		table/table.hpp
		manager/manager.cpp
		tests/tests.cpp
	)
	target_include_directories(package_manager_tests 
		PRIVATE 
		${CMAKE_CURRENT_SOURCE_DIR}
	)
	if(Catch2_FOUND)
		target_link_libraries(package_manager_tests PRIVATE Catch2::Catch2WithMain)
	elseif(CATCH2_INCLUDE_DIRS)
		target_include_directories(package_manager_tests PRIVATE ${CATCH2_INCLUDE_DIRS})
	endif()
	target_link_libraries(package_manager_tests PRIVATE Threads::Threads)
	if(MSVC)
		target_compile_options(package_manager_tests PRIVATE /W4)
	else()
		target_compile_options(package_manager_tests PRIVATE -Wall -Wextra -Wno-unused-parameter)
	endif()
	target_compile_definitions(package_manager_tests PRIVATE CATCH_CONFIG_MAIN)
endif()
