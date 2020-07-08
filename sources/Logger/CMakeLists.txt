cmake_minimum_required(VERSION 3.6) 

set(THIS Logger)

list(APPEND THIS_INCLUDES_DIRS
    ${INCLUDES_DIR}/
)

file(GLOB sources_list "${CMAKE_CURRENT_LIST_DIR}/*.cpp")

INCLUDE_DIRS_AND_FILES("${THIS_INCLUDES_DIRS}" THIS_INCLUDES)

add_library(${THIS})

target_sources(${THIS} PRIVATE 
                       ${THIS_INCLUDES}
                       ${sources_list}
)

target_link_libraries(${THIS} PUBLIC 
                              spdlog::spdlog
                              nlohmann_json::nlohmann_json
)

if(UNIX AND CMAKE_BUILD_TYPE STREQUAL "Debug") 
    target_link_libraries(${THIS} PRIVATE 
                                  gcov
    )
endif()

if(ENABLE_ASYNC_LOGGING)
    add_compile_definitions(ASYNC_LOGGING)
endif()

if(NOT SET_CONFIG_FILEPATH STREQUAL "")
        add_compile_definitions(CONFIG_PATH="${SET_CONFIG_FILEPATH}")
endif()

target_include_directories(${THIS} PUBLIC
                           $<BUILD_INTERFACE:${INCLUDES_DIR}/>
                           $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
                           $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/>
)

PRINT_TARGET_PROPERTIES(${THIS})

install(
    TARGETS ${THIS}
    EXPORT ${PROJECT_NAME}Targets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(
    DIRECTORY ${THIS_INCLUDES_DIRS}
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(
    FILES ${PROJECT_SOURCE_DIR}/exampleConfig.json
    DESTINATION ${CMAKE_INSTALL_LOCALEDIR}
)