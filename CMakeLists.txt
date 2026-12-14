cmake_minimum_required(VERSION 3.22)
project(StarFuel LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

include(FetchContent)
FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/6.2.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP OFF
)
FetchContent_MakeAvailable(raylib)

add_executable(StarFuel
    src/main.cpp
    src/ship.cpp
    src/bullet.cpp
    src/asteroid.cpp
    src/game.cpp
    src/background.cpp
    src/explosion.cpp
    src/enemy_bullet.cpp
    src/menu.cpp
    src/boss.cpp
    src/save.cpp
)
target_link_libraries(StarFuel PRIVATE raylib)

add_custom_command(TARGET StarFuel POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets
            $<TARGET_FILE_DIR:StarFuel>/assets
)

if (MSVC)
    target_compile_options(StarFuel PRIVATE /utf-8)
    target_link_options(StarFuel PRIVATE
        $<$<CONFIG:Release>:/SUBSYSTEM:WINDOWS>
        $<$<CONFIG:Release>:/ENTRY:mainCRTStartup>
    )
endif()
