cmake_minimum_required(VERSION 3.21) 

#@+ ======================== User MODULE NAME configuration ============================
set(THIS Example)
#@- =========================== END OF USER CONFIGURATION ===============================

set(MODULE_NAME ${PROJECT_NAME}_${THIS})

list(APPEND PUBLIC_INCLUDES_DIRS
)

file(GLOB sources_list "${CMAKE_CURRENT_LIST_DIR}/*.cpp")

INCLUDE_DIRS_AND_FILES("${CMAKE_CURRENT_LIST_DIR}/Examples" examples_list)

add_executable(${MODULE_NAME})

target_sources(${MODULE_NAME} PRIVATE 
                       ${sources_list}
                       ${examples_list}
)

#@+ ======================== User DEPENDENCIES configuration ============================
target_link_libraries(${MODULE_NAME} PRIVATE 
                              ${PROJECT_NAME}_SPD_Repo
)

if(ENABLE_ASYNC_LOGGING)
    add_compile_definitions(ASYNC_LOGGING)
    target_link_libraries(${MODULE_NAME} PRIVATE 
                                  Threads::Threads
    )
endif()
#@- =========================== END OF USER CONFIGURATION ===============================

if(NOT SET_CONFIG_FILEPATH STREQUAL "")
        add_compile_definitions(CONFIG_PATH="${SET_CONFIG_FILEPATH}")
endif()

PRINT_TARGET_PROPERTIES(${MODULE_NAME})

add_custom_command(TARGET ${MODULE_NAME} POST_BUILD 
                    COMMAND ${CMAKE_COMMAND} -E copy
                        "${PROJECT_SOURCE_DIR}/exampleConfig.json"
                        $<TARGET_FILE_DIR:${MODULE_NAME}> 
                    COMMENT "Copying Logger Configuration."
                        VERBATIM
)

if(WIN32)
    add_custom_command(TARGET ${MODULE_NAME} POST_BUILD
                        COMMAND ${CMAKE_COMMAND} -E copy 
                        -t $<TARGET_FILE_DIR:${MODULE_NAME}> 
                        $<TARGET_RUNTIME_DLLS:${MODULE_NAME}>
                        COMMAND_EXPAND_LISTS
    )
    # Workaround to get conan .dll files into build
    foreach(directory ${CONAN_RUNTIME_LIB_DIRS})
        file(GLOB dir_dependencies "${directory}/*.dll")
        if(dir_dependencies)
            list(APPEND dependencies "${dir_dependencies}")
        endif()
    endforeach()
    add_custom_command(TARGET ${MODULE_NAME} POST_BUILD
                        COMMAND ${CMAKE_COMMAND} -E copy 
                        -t $<TARGET_FILE_DIR:${MODULE_NAME}> 
                        ${dependencies}
                        COMMAND_EXPAND_LISTS
    )
endif()