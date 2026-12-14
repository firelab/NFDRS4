cmake_minimum_required (VERSION 3.13)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

project (
	NFDRS4
	VERSION 1.0
	DESCRIPTION "National Fire Danger Rating System 4"
	LANGUAGES CXX)

if (NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE "Release")
endif()

option(USE_RAPIDYAML "Use rapidyaml library for configuration file reading" OFF)
option(USE_CONFIG4CPP "Use config4cpp for configuration file reading" OFF)
if(NOT USE_RAPIDYAML AND NOT USE_CONFIG4CPP)
  MESSAGE(FATAL_ERROR "ERROR, one of USE_CONFIG4CPP or USE_RAPIDYAML must be selected")
endif()
if(USE_RAPIDYAML AND USE_CONFIG4CPP)
  MESSAGE(FATAL_ERROR "ERROR, only one of USE_CONFIG4CPP or USE_RAPIDYAML must be selected")
endif()

# Only do these if this is the main project, and not if it is included through add_subdirectory
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)

  # Let's ensure -std=c++xx instead of -std=g++xx
  set(CMAKE_CXX_EXTENSIONS OFF)

  # Let's nicely support folders in IDEs
  set_property(GLOBAL PROPERTY USE_FOLDERS ON)

endif()

if(USE_RAPIDYAML)
  find_package(ryml REQUIRED)
  message(STATUS "Found ryml: ${ryml_DIR}")
endif(USE_RAPIDYAML)

add_subdirectory(lib)

add_subdirectory(app)

#install locations for apps, headers, and libs
set(app_dest "bin")
set(include_dest "include")
set(lib_dest "lib")

