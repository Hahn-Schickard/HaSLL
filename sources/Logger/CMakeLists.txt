cmake_minimum_required(VERSION 3.6) 

set(THIS Logger)

list(APPEND PUBLIC_INCLUDES_DIRS
    ${INCLUDES_DIR}/Logger
)

file(GLOB sources_list "${CMAKE_CURRENT_LIST_DIR}/*.cpp")

INCLUDE_DIRS_AND_FILES("${PUBLIC_INCLUDES_DIRS}" PUBLIC_INCLUDES)

add_library(${THIS})

target_sources(${THIS} PRIVATE 
                       ${sources_list}
)

target_link_libraries(${THIS} PUBLIC 
                              spdlog::spdlog
                              PRIVATE
                              nlohmann_json::nlohmann_json
)

if(USE_STD_CONSOLE_OUTPUT)
    add_compile_definitions(USE_STD_OUT_SINK)
endif()

if(ENABLE_ASYNC_LOGGING)
    add_compile_definitions(ASYNC_LOGGING)
    if(NOT SET_MESSAGE_QUEUE_SIZE STREQUAL "")
        add_compile_definitions(MESSAGE_QUEUE_SIZE=${SET_MESSAGE_QUEUE_SIZE})
    endif()
    if(NOT SET_THREAD_COUNT STREQUAL "")
        add_compile_definitions(THREAD_COUNT=${SET_THREAD_COUNT})
    endif()
endif()

if(NOT SET_LOG_DIR_PATH STREQUAL "")
    add_compile_definitions(LOG_DIR_PATH="${SET_LOG_DIR_PATH}")
endif()

if(NOT SET_LOGFILE_NAME STREQUAL "")
    add_compile_definitions(LOGFILE_NAME="${SET_LOGFILE_NAME}")
endif()

target_include_directories(${THIS} INTERFACE
                           $<BUILD_INTERFACE:${INCLUDES_DIR}/Logger>
                           $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
                           $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/Logger>
                           $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/>
)

if(UNIX)
    target_link_libraries(${THIS} PUBLIC 
                                  gcov
    )
endif()

if(CLANG_TIDY_EXE)               
    set_target_properties(
        ${THIS} PROPERTIES
        CMAKE_CXX_CLANG_TIDY "${CMAKE_CXX_CLANG_TIDY}"
    )
    target_clangformat_setup(${THIS})
endif() 

PRINT_TARGET_PROPERTIES(${THIS})

add_custom_command(TARGET ${THIS} POST_BUILD 
                    COMMAND ${CMAKE_COMMAND} -E make_directory 
                        ${CMAKE_BINARY_DIR}/bin
                    COMMAND ${CMAKE_COMMAND} -E copy 
                        $<TARGET_FILE:${THIS}> 
                        "${CMAKE_BINARY_DIR}/bin"
                    COMMENT "Copying shared library files from ${CMAKE_CURRENT_BINARY_DIR} directory to ${CMAKE_BINARY_DIR}/bin directory."
                        VERBATIM
)

install(
    TARGETS ${THIS}
    EXPORT ${PROJECT_NAME}Targets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(
    DIRECTORY ${PUBLIC_INCLUDES_DIRS}
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)