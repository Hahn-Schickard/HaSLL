#@+ ======================== User MODULE NAME configuration ============================
set(THIS Example)
#@- =========================== END OF USER CONFIGURATION ===============================

set(TARGET ${PROJECT_NAME}_${THIS})

#@+ =========================== User TARGET configuration ===============================
file(GLOB sources_list "${CMAKE_CURRENT_LIST_DIR}/*.cpp")
INCLUDE_DIRS_AND_FILES("${CMAKE_CURRENT_LIST_DIR}/Examples" examples_list)

add_executable(${TARGET})

target_sources(${TARGET} 
    PRIVATE 
        ${sources_list}
        ${examples_list}
)

#@+ ======================== User DEPENDENCIES configuration ============================
target_link_libraries(${TARGET} 
    PRIVATE 
        ${PROJECT_NAME}_SPD_Repo
)

if(ENABLE_ASYNC_LOGGING)
    add_compile_definitions(ASYNC_LOGGING)
    target_link_libraries(${TARGET} 
        PRIVATE 
            Threads::Threads
    )
endif()
#@- =========================== END OF USER CONFIGURATION ===============================

# if(NOT SET_CONFIG_FILEPATH STREQUAL "")
#         add_compile_definitions(CONFIG_PATH="${SET_CONFIG_FILEPATH}")
# endif()

PRINT_TARGET_PROPERTIES(${TARGET})

add_custom_command(TARGET ${TARGET} POST_BUILD 
                    COMMAND ${CMAKE_COMMAND} -E copy
                        "${PROJECT_SOURCE_DIR}/exampleConfig.json"
                        $<TARGET_FILE_DIR:${TARGET}> 
                    COMMENT "Copying Logger Configuration."
                        VERBATIM
)

IMPORT_TARGET_DLLS(${TARGET})