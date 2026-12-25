# Zeta - CMakeLists.txt
#  ______  ______________  ___
# |__   / |  ___|___  ___|/   \
#   /  /__|  __|   |  |  /  -  \
#  /______|_____|  |__| /__/ \__\
# Copyright (C) 2006-2026 Manuel Sainz de Baranda y Goñi.
# # Released under the terms of the GNU Lesser General Public License v3.

cmake_minimum_required(
	# 3.12: project(... HOMEPAGE_URL <url-string>)
	VERSION 3.12...${CMAKE_VERSION})

if(	CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR AND
	NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES
)
	set(CMAKE_BUILD_TYPE Release)
endif()

file(READ "${CMAKE_CURRENT_SOURCE_DIR}/API/Z/version.h" _)
string(REGEX MATCH ".*Z_LIBRARY_VERSION_STRING \"([^\n]*)\".*" _ ${_})

if(DEFINED Zeta_WITH_TESTS AND Zeta_WITH_TESTS)
	project(Zeta
		VERSION ${CMAKE_MATCH_1}
		LANGUAGES C CXX
		DESCRIPTION "Header-only general purpose library"
		HOMEPAGE_URL "https://zeta.st")
else()
	project(Zeta
		VERSION ${CMAKE_MATCH_1}
		LANGUAGES C
		DESCRIPTION "Header-only general purpose library"
		HOMEPAGE_URL "https://zeta.st")
endif()

unset(_)

if(	DEFINED Zeta_WITH_TESTS AND Zeta_WITH_TESTS AND APPLE AND
	CMAKE_VERSION VERSION_GREATER_EQUAL 3.16)
	enable_language(OBJCXX)
endif()

execute_process(
	COMMAND ${CMAKE_COMMAND} -E echo
		"${PROJECT_NAME} v${PROJECT_VERSION}")

include(GNUInstallDirs)

set(${PROJECT_NAME}_INSTALL_CMAKEDIR
"${CMAKE_INSTALL_DATAROOTDIR}/${PROJECT_NAME}/cmake" CACHE STRING
"${PROJECT_NAME}: \
Directory in which to install the CMake config-file package.")

set(${PROJECT_NAME}_INSTALL_PKGCONFIGDIR
"${CMAKE_INSTALL_DATAROOTDIR}/pkgconfig" CACHE STRING
"${PROJECT_NAME}: \
Directory in which to install the pkg-config file.")

set(${PROJECT_NAME}_SPHINX_HTML_THEME
"" CACHE STRING
"${PROJECT_NAME}: \
Sphinx theme for the documentation in HTML format.")

option(${PROJECT_NAME}_WITH_CMAKE_SUPPORT
"${PROJECT_NAME}: \
Generate and install the CMake config-file package."
NO)

option(${PROJECT_NAME}_WITH_HTML_DOCUMENTATION
"${PROJECT_NAME}: \
Build and install the documentation in HTML format."
NO)

option(${PROJECT_NAME}_WITH_PDF_DOCUMENTATION
"${PROJECT_NAME}: \
Build and install the documentation in PDF format."
NO)

option(${PROJECT_NAME}_WITH_PKGCONFIG_SUPPORT
"${PROJECT_NAME}: \
Generate and install the pkg-config file."
NO)

option(${PROJECT_NAME}_WITH_STANDARD_DOCUMENTS
"${PROJECT_NAME}: \
Install the standard text documents distributed with the package: \
AUTHORS, COPYING, COPYING.LESSER, HISTORY and README."
NO)

option(${PROJECT_NAME}_WITH_TESTS
"${PROJECT_NAME}: \
Build the test suite."
NO)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/CMake")
add_library(${PROJECT_NAME} INTERFACE)

target_include_directories(
	${PROJECT_NAME} INTERFACE
	"$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/API>"
	"$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")

install(TARGETS ${PROJECT_NAME} EXPORT ${PROJECT_NAME}_Targets)

install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/API/Z"
	DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
	COMPONENT ${PROJECT_NAME}_Development)

if(${PROJECT_NAME}_WITH_CMAKE_SUPPORT)
	include(CMakePackageConfigHelpers)

	install(EXPORT ${PROJECT_NAME}_Targets
		DESTINATION "${${PROJECT_NAME}_INSTALL_CMAKEDIR}"
		FILE ${PROJECT_NAME}Targets.cmake
		COMPONENT ${PROJECT_NAME}_Development)

	write_basic_package_version_file(
		"${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
		VERSION ${PROJECT_VERSION}
		COMPATIBILITY SameMajorVersion)

	configure_package_config_file(
		"${CMAKE_CURRENT_SOURCE_DIR}/support/${PROJECT_NAME}Config.cmake.in"
		"${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
		INSTALL_DESTINATION "${${PROJECT_NAME}_INSTALL_CMAKEDIR}")

	install(FILES
		"${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
		"${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
		DESTINATION "${${PROJECT_NAME}_INSTALL_CMAKEDIR}"
		COMPONENT ${PROJECT_NAME}_Development)
endif()

if(${PROJECT_NAME}_WITH_PKGCONFIG_SUPPORT)
	configure_file(
		"${CMAKE_CURRENT_SOURCE_DIR}/support/${PROJECT_NAME}.pc.in"
		"${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.pc"
		@ONLY)

	install(FILES "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.pc"
		DESTINATION "${${PROJECT_NAME}_INSTALL_PKGCONFIGDIR}"
		COMPONENT ${PROJECT_NAME}_Development)
endif()

if(${PROJECT_NAME}_WITH_STANDARD_DOCUMENTS)
	install(FILES	"${CMAKE_CURRENT_SOURCE_DIR}/AUTHORS"
			"${CMAKE_CURRENT_SOURCE_DIR}/COPYING"
			"${CMAKE_CURRENT_SOURCE_DIR}/COPYING.LESSER"
		DESTINATION "${CMAKE_INSTALL_DOCDIR}"
		COMPONENT ${PROJECT_NAME}_Development)
endif()

if(${PROJECT_NAME}_WITH_HTML_DOCUMENTATION OR ${PROJECT_NAME}_WITH_PDF_DOCUMENTATION)
	add_subdirectory(documentation)
endif()

if(${PROJECT_NAME}_WITH_TESTS)
	include(CTest)

	file(	GLOB _test_sources
		"${CMAKE_CURRENT_SOURCE_DIR}/sources/test-*.c"
		"${CMAKE_CURRENT_SOURCE_DIR}/sources/test-*.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/sources/test-*.mm")

	foreach(_test_source IN LISTS _test_sources)
		if(_test_source MATCHES "\\.mm$")
			if(NOT CMAKE_OBJCXX_COMPILER_LOADED)
				continue()
			endif()

			set(_test_language OBJCXX)
		elseif(_test_source MATCHES "\\.cpp$")
			set(_test_language CXX)
		elseif(_test_source MATCHES "\\.c$")
			set(_test_language C)
		else()
			continue()
		endif()

		get_filename_component(_test_filename "${_test_source}" NAME)

		file(STRINGS "${_test_source}" _test_header LIMIT_COUNT 1)
		string(REPLACE "\\;" ";" _test_title "${_test_header}")
		string(REGEX REPLACE "^/\\*[ \t]*Zeta[ \t]*-[ \t]*" "" _test_title "${_test_title}")
		string(REGEX REPLACE "[ \t]*\\*/[ \t]*$" "" _test_title "${_test_title}")

		string(	REGEX REPLACE
			"[ \t]*\\([ \t]*((C\\+\\+|C)[0-9]+[ \t]*;?[ \t]*)+\\)[ \t]*$"
			"" _test_title "${_test_title}")

		string(REGEX MATCHALL "\\([^()]*\\)" _test_parentheses "${_test_header}")

		set(_test_standards)

		if(_test_parentheses)
			list(GET _test_parentheses -1 _test_parenthesis)

			string(	REGEX MATCHALL
				"(C\\+\\+[0-9]+|C[0-9]+)"
				_test_standards "${_test_parenthesis}")
		endif()

		if(NOT _test_standards)
			if(_test_language STREQUAL "CXX")
				set(_test_standards "C++98")
			else()
				set(_test_standards "C89")
			endif()
		endif()

		list(LENGTH _test_standards _test_standard_count)

		foreach(_test_standard_token IN LISTS _test_standards)
			string(REGEX MATCH "[0-9]+" _test_standard "${_test_standard_token}")

			if(_test_language STREQUAL "C" AND _test_standard STREQUAL "89")
				set(_test_cmake_standard 90)
			elseif(_test_language STREQUAL "CXX" AND _test_standard STREQUAL "03")
				set(_test_cmake_standard 98)
			else()
				set(_test_cmake_standard "${_test_standard}")
			endif()

			if(_test_standard_count GREATER 1)
				string(REPLACE "C++" "CXX" _test_standard_suffix "${_test_standard_token}")
				set(_test_target "${_test_filename}-${_test_standard_suffix}")
			else()
				set(_test_target "${_test_filename}")
			endif()

			add_executable(${_test_target} "${_test_source}")

			set_target_properties(${_test_target} PROPERTIES
				${_test_language}_STANDARD ${_test_cmake_standard}
				${_test_language}_STANDARD_REQUIRED YES
				${_test_language}_EXTENSIONS NO)

			set(_test_compiler_id "${CMAKE_${_test_language}_COMPILER_ID}")

			if(	_test_compiler_id STREQUAL "MSVC" OR
				CMAKE_${_test_language}_SIMULATE_ID STREQUAL "MSVC"
			)
				target_compile_options(${_test_target} PRIVATE "/W4")

				if(NOT _test_language STREQUAL "C")
					target_compile_options(${_test_target} PRIVATE "/permissive-")
				endif()

			elseif(_test_compiler_id MATCHES "^(GNU|Clang|AppleClang)$")
				target_compile_options(
					${_test_target} PRIVATE "-Wall" "-Wextra" "-pedantic")
			endif()

			if(	_test_language STREQUAL "CXX"				 AND
				_test_standard STREQUAL "03"				 AND
				CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$" AND
				NOT CMAKE_CXX_SIMULATE_ID STREQUAL "MSVC"
			)
				target_compile_options(${_test_target} PRIVATE "-std=c++03")
			endif()

			target_link_libraries(${_test_target} PRIVATE ${PROJECT_NAME})

			if(_test_language STREQUAL "OBJCXX")
				target_compile_options(${_test_target} PRIVATE "-fobjc-arc" "-fobjc-exceptions")
				target_link_libraries(${_test_target} PRIVATE "-framework Foundation")
			endif()

			if(NOT _test_title)
				set(_test_run_name "${_test_target}")
			elseif(_test_standard_count GREATER 1)
				set(_test_run_name "${_test_title} (${_test_standard_token})")
			else()
				set(_test_run_name "${_test_title}")
			endif()

			add_test(
				NAME "${_test_run_name}"
				COMMAND ${_test_target}
				WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
		endforeach()

		unset(_test_cmake_standard )
		unset(_test_compiler_id    )
		unset(_test_standards	   )
		unset(_test_standard	   )
		unset(_test_standard_token )
		unset(_test_standard_suffix)
		unset(_test_standard_count )
		unset(_test_run_name	   )
	endforeach()

	unset(_test_source     )
	unset(_test_sources    )
	unset(_test_language   )
	unset(_test_header     )
	unset(_test_title      )
	unset(_test_parentheses)
	unset(_test_parenthesis)
	unset(_test_filename   )
	unset(_test_target     )
endif()

if(NOT CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
	execute_process(
		COMMAND ${CMAKE_COMMAND} -E echo
			"${PROJECT_NAME} v${PROJECT_VERSION} END")
endif()

# CMakeLists.txt EOF
