cmake_minimum_required(VERSION 3.21) 

set(THIS EXAMPLE)

list(APPEND PUBLIC_INCLUDES_DIRS
)

file(GLOB sources_list "${CMAKE_CURRENT_LIST_DIR}/*.cpp")

INCLUDE_DIRS_AND_FILES("${CMAKE_CURRENT_LIST_DIR}/Examples" examples_list)

add_executable(${THIS})

target_sources(${THIS} PRIVATE 
                       ${sources_list}
                       ${examples_list}
)

target_link_libraries(${THIS} PRIVATE 
                              ${PROJECT_NAME}_SPD_Repo
)

if(ENABLE_ASYNC_LOGGING)
    add_compile_definitions(ASYNC_LOGGING)
    target_link_libraries(${THIS} PRIVATE 
                                  Threads::Threads
    )
endif()

if(NOT SET_CONFIG_FILEPATH STREQUAL "")
        add_compile_definitions(CONFIG_PATH="${SET_CONFIG_FILEPATH}")
endif()

PRINT_TARGET_PROPERTIES(${THIS})

add_custom_command(TARGET ${THIS} POST_BUILD 
                    COMMAND ${CMAKE_COMMAND} -E copy
                        "${PROJECT_SOURCE_DIR}/exampleConfig.json"
                        $<TARGET_FILE_DIR:${THIS}> 
                    COMMENT "Copying Logger Configuration."
                        VERBATIM
)

if(WIN32)
    add_custom_command(TARGET ${THIS} POST_BUILD
                        COMMAND ${CMAKE_COMMAND} -E copy 
                        -t $<TARGET_FILE_DIR:${THIS}> 
                        $<TARGET_RUNTIME_DLLS:${THIS}>
                        COMMAND_EXPAND_LISTS
    )
endif()