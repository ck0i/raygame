file(GLOB_RECURSE EXAMPLE01_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)
add_executable(Example01 ${EXAMPLE01_SOURCES})

target_include_directories(Example01
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(Example01 PRIVATE
        raygame
)

add_custom_command(
        TARGET Example01 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/resources"
        "$<TARGET_FILE_DIR:Example01>/resources"
        COMMENT "Moving resources, to the exmaple directory"
)