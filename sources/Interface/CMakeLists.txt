#@+ ======================== User MODULE NAME configuration ============================
set(THIS Interface)
#@- =========================== END OF USER CONFIGURATION ===============================

set(TARGET ${PROJECT_NAME}_${THIS})

#@+ =========================== User TARGET configuration ===============================
file(GLOB THIS_INCLUDES ${PUBLIC_INCLUDES_DIR}/*.hpp)
file(GLOB sources_list "${CMAKE_CURRENT_LIST_DIR}/*.cpp")

add_library(${TARGET})                

target_sources(${TARGET} 
    PRIVATE 
        ${THIS_INCLUDES}
        ${sources_list}
)

target_link_libraries(${TARGET} 
    PUBLIC 
        fmt::fmt-header-only
)

target_include_directories(${TARGET}
    PUBLIC
        $<BUILD_INTERFACE:${PUBLIC_INCLUDES_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME}>
)
#@- =========================== END OF USER CONFIGURATION ===============================

target_compile_features(${TARGET} INTERFACE cxx_std_17)

PRINT_TARGET_PROPERTIES(${TARGET})

GENERATE_EXPORT_FILE(${TARGET} EXPORT_HEADER)

INSTALL_TARGET(${TARGET})

INSTALL_HEADERS(HEADERS "${THIS_INCLUDES}" "${EXPORT_HEADER}")
