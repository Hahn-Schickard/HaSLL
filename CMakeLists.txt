cmake_minimum_required(VERSION 3.6)

#@+ ========================== User PROJECT NAME configuration ===========================
set(THIS HaSLL)
#@- ===================== END OF USER CONFIGURATION =========================

project(${THIS} CXX)

enable_testing()

set(INCLUDES_DIR "${PROJECT_SOURCE_DIR}/includes")
set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${CMAKE_CURRENT_SOURCE_DIR}/cmake")
set(DOCS_DIR "${PROJECT_SOURCE_DIR}/docs/code_documentation")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(VERBOSE_FILE_INCLUSION ON)
set(BUILD_SHARED_LIBS ON CACHE BOOL "Builds as a shared library.")

include(GNUInstallDirs)
include(macros)
include(conan_install)
execute_conan_install()

#@+ ========================== User PACKAGES configuration ===========================
find_package(spdlog REQUIRED)
#@- ===================== END OF USER CONFIGURATION =========================

#@+ ========================== User DEFINITIONS configuration ===========================
set(ENABLE_ASYNC_LOGGING ON CACHE BOOL "Enables fully asynchornos, logging in blocking mode on full queue")
set(SET_CONFIG_FILEPATH "../config/loggerConfig.json" CACHE STRING "Sets the path to the logger configuration file.")
#@- ===================== END OF USER CONFIGURATION =========================

add_subdirectory(sources)
add_subdirectory(unit_tests)

WRITE_PKG_CONFIG_IN_FILE(${PROJECT_NAME})		
        
include(CMakePackageConfigHelpers)	

configure_package_config_file(		
  "${PROJECT_SOURCE_DIR}/${PROJECT_NAME}Config.cmake.in"		
  "${PROJECT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"		
  INSTALL_DESTINATION ${THIS_PACKAGE_NAME}/
)	

install(EXPORT ${PROJECT_NAME}Targets		
        FILE ${PROJECT_NAME}Targets.cmake		
        NAMESPACE ${PROJECT_NAME}::		
        DESTINATION ${CMAKE_INSTALL_PREFIX}
)

install(FILES 
        ${PROJECT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
        DESTINATION ${CMAKE_INSTALL_PREFIX}
)

install(FILES README.md	CHANGELOG
        DESTINATION ${CMAKE_INSTALL_INFODIR}
)

install(DIRECTORY ${DOCS_DIR}
        DESTINATION ${CMAKE_INSTALL_DOCDIR}
)