cmake_minimum_required(VERSION 3.6)

set(THIS Unit_Tests_Runner)

file(GLOB Serializer_Tests "${CMAKE_CURRENT_LIST_DIR}/Serializer_Tests/*")
file(GLOB LoggerRepository_Tests "${CMAKE_CURRENT_LIST_DIR}/LoggerRepository_Tests/*")

find_package(GTest REQUIRED)
find_package(GMock REQUIRED)

add_executable(${THIS})
target_sources(${THIS} PRIVATE 
                       "testRunner.cpp"
                       ${Serializer_Tests}
                       ${LoggerRepository_Tests}
)

target_link_libraries(${THIS} PUBLIC
                              GTest::GTest
                              GMock::GMock
                              Logger
                              stdc++fs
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
