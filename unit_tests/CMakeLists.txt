#@+ =================== User TEST SUIT TARGET NAME configuration ========================
set(THIS Unit_Tests_Runner)
#@- =========================== END OF USER CONFIGURATION ===============================

#@+ ======================== User TEST_SUITES configuration =============================
file(GLOB Serializer_Tests "${CMAKE_CURRENT_LIST_DIR}/Serializer_Tests/*.cc")
file(GLOB LoggerRepository_Tests "${CMAKE_CURRENT_LIST_DIR}/LoggerRepository_Tests/*.cc")

list(APPEND TEST_SUITES
    ${Serializer_Tests}
    ${LoggerRepository_Tests}
)
#@- =========================== END OF USER CONFIGURATION ===============================
add_executable(${THIS})

target_sources(${THIS}
    PRIVATE
        "testRunner.cpp"
        ${TEST_SUITES}
)

#@+ ======================= User TEST DEPENDENCIES configuration ===========================
list(APPEND TEST_DEPENDENCIES
    ${PROJECT_NAME}_SPD_Repo
    spdlog::spdlog_header_only
)
#@- =========================== END OF USER CONFIGURATION ===============================
target_link_libraries(${THIS}
    PRIVATE
        GTest::gtest
        GTest::gmock
        ${TEST_DEPENDENCIES}
)

add_test(
    NAME ${THIS}
    COMMAND ${THIS}
)

set_target_properties(${THIS}
    PROPERTIES
        CXX_STANDARD 17
)

PRINT_TARGET_PROPERTIES(${THIS})
if(ENABLE_ASYNC_LOGGING)
    add_compile_definitions(ASYNC_LOGGING)
endif()

add_custom_command(TARGET ${THIS} PRE_BUILD
                   COMMAND ${CMAKE_COMMAND} -E copy_directory
                   ${CMAKE_CURRENT_LIST_DIR}/configs/
                   $<TARGET_FILE_DIR:${THIS}>
)

IMPORT_TARGET_DLLS(${THIS})
