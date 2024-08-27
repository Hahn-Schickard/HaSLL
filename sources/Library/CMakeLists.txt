cmake_minimum_required(VERSION 3.6) 

#@+ ======================== User MODULE NAME configuration ============================
set(THIS SPD_Repo)
#@- =========================== END OF USER CONFIGURATION ===============================

set(MODULE_NAME ${PROJECT_NAME}_${THIS})

list(APPEND THIS_INCLUDES_DIRS
            ${INCLUDES_DIR}
)

file(GLOB sources_list "${CMAKE_CURRENT_LIST_DIR}/*.cpp")

INCLUDE_DIRS_AND_FILES("${THIS_INCLUDES_DIRS}" THIS_INCLUDES)

add_library(${MODULE_NAME})

target_sources(${MODULE_NAME} PRIVATE 
                       ${THIS_INCLUDES}
                       ${sources_list}
)

#@+ ======================== User DEPENDENCIES configuration ============================
target_link_libraries(${MODULE_NAME} PUBLIC                                                        
                              ${PROJECT_NAME}_Interface
                              PRIVATE
                              spdlog::spdlog_header_only
                              nlohmann_json::nlohmann_json
                              stdc++fs

)

if(ENABLE_ASYNC_LOGGING)
    target_link_libraries(${MODULE_NAME} PUBLIC 
                          Threadsafe_Containers::Threadsafe_Containers
    )
    add_compile_definitions(ASYNC_LOGGING)
endif()
#@- =========================== END OF USER CONFIGURATION ===============================

target_compile_features(${MODULE_NAME} PUBLIC cxx_std_17)

target_include_directories(${MODULE_NAME} PUBLIC
                           $<BUILD_INTERFACE:${INCLUDES_DIR}>
                           $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
                           $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/>
)

PRINT_TARGET_PROPERTIES(${MODULE_NAME})

install(
    TARGETS ${MODULE_NAME}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(
    FILES ${THIS_INCLUDES}
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME}
)