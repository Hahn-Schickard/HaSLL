#@+ ======================== User MODULE NAME configuration ============================
set(THIS SPD_Repo)
#@- =========================== END OF USER CONFIGURATION ===============================

set(TARGET ${PROJECT_NAME}_${THIS})

#@+ =========================== User TARGET configuration ===============================
file(GLOB THIS_INCLUDES ${PRIVATE_INCLUDES_DIR}/*.hpp)
file(GLOB sources_list "${CMAKE_CURRENT_LIST_DIR}/*.cpp")

add_library(${TARGET})

target_sources(${TARGET} 
    PRIVATE
        ${THIS_INCLUDES}
        ${sources_list}
)

target_link_libraries(${TARGET} 
    PUBLIC                                                        
        ${PROJECT_NAME}_Interface
    PRIVATE
        spdlog::spdlog_header_only
        nlohmann_json::nlohmann_json
        stdc++fs

)

target_include_directories(${TARGET}
    PUBLIC
        $<BUILD_INTERFACE:${PRIVATE_INCLUDES_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME}>
)
#@- =========================== END OF USER CONFIGURATION ===============================

target_compile_features(${TARGET} INTERFACE cxx_std_17)

PRINT_TARGET_PROPERTIES(${TARGET})

INSTALL_TARGET(${TARGET})
