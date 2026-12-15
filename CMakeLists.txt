cmake_minimum_required(VERSION 3.24)
project(SkyTide C)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
add_library(aiv_collections STATIC vendor/aiv-collections/src/xvector.c)
target_include_directories(aiv_collections PUBLIC vendor/aiv-collections/include)
add_library(game src/game.c)
target_link_libraries(game PRIVATE aiv_collections)
target_include_directories(game PUBLIC src)
enable_testing()
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory(vendor/raylib)
add_executable(check_game tests/check.c tests/runner.c)

target_include_directories(check_game PRIVATE vendor/clove)
add_executable(SkyTide src/main.c)
if(WIN32)
    enable_language(RC)
    target_sources(SkyTide PRIVATE src/icon.rc)
    target_include_directories(SkyTide PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
endif()
target_link_libraries(SkyTide PRIVATE game raylib)

target_link_libraries(check_game PRIVATE game)
add_test(NAME gameplay COMMAND check_game)
add_custom_command(TARGET SkyTide POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:SkyTide>/assets")



