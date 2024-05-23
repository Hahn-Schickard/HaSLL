cmake_minimum_required(VERSION 3.6)

set(THIS Unit_Tests_Runner)

file(GLOB Serializer_Tests "${CMAKE_CURRENT_LIST_DIR}/Serializer_Tests/*")
file(GLOB LoggerRepository_Tests "${CMAKE_CURRENT_LIST_DIR}/LoggerRepository_Tests/*")

#@+ ====================== User TEST_SUITES configuration ==========================
list(APPEND TEST_SUITES
                       ${Serializer_Tests}
                       ${LoggerRepository_Tests}
)
#@- ========================= END OF USER CONFIGURATION ============================

find_package(GTest REQUIRED)

add_executable(${THIS})
target_sources(${THIS} PRIVATE
                       "testRunner.cpp"
                       ${TEST_SUITES}
)

#@+ ==================== User TEST_DEPENDCIES configuration =======================
list(APPEND TEST_DEPENDCIES
                              ${PROJECT_NAME}_SPD_Repo
                              spdlog::spdlog_header_only
                              stdc++fs
)
#@- ========================= END OF USER CONFIGURATION ===========================

target_link_libraries(${THIS} PUBLIC
                              ${TEST_DEPENDCIES}
                              GTest::gtest
                              GTest::gmock
)

add_test(
    NAME ${THIS}
    COMMAND ${THIS}
)

set_target_properties(${THIS} PROPERTIES
                              CXX_STANDARD 17
)

if(ENABLE_ASYNC_LOGGING)
    add_compile_definitions(ASYNC_LOGGING)
endif()

add_custom_command(TARGET ${THIS} PRE_BUILD
                   COMMAND ${CMAKE_COMMAND} -E copy_directory
                   ${CMAKE_CURRENT_LIST_DIR}/Serializer_Tests/configs/
                   $<TARGET_FILE_DIR:${THIS}>
)
