cmake_minimum_required(VERSION 3.6) 

set(THIS EXAMPLE)

list(APPEND PUBLIC_INCLUDES_DIRS
)

file(GLOB sources_list "${CMAKE_CURRENT_LIST_DIR}/*.cpp")

INCLUDE_DIRS_AND_FILES("${PUBLIC_INCLUDES_DIRS}" PUBLIC_INCLUDES)

add_executable(${THIS})

target_sources(${THIS} PRIVATE 
                       ${sources_list}
)

target_link_libraries(${THIS} PRIVATE 
                              Logger
)

PRINT_TARGET_PROPERTIES(${THIS})
