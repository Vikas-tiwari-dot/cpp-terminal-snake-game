cmake_minimum_required(VERSION 3.13)

project(VikasConsoleSnake VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CURSES_NEED_NCURSES TRUE)
find_package(Curses REQUIRED)

add_executable(snake
    src/main.cpp
    src/game.cpp
    src/snake.cpp
)

target_include_directories(snake PRIVATE
    ${CURSES_INCLUDE_DIRS}
    ${CURSES_INCLUDE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(snake PRIVATE ${CURSES_LIBRARIES})

target_compile_options(snake PRIVATE -Wall -Wextra -Wpedantic)

install(TARGETS snake RUNTIME DESTINATION bin)


include(CTest)
if(BUILD_TESTING)
    add_executable(snake_tests
        tests/snake_tests.cpp
        src/snake.cpp
    )
    target_include_directories(snake_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    add_test(NAME snake_logic COMMAND snake_tests)
endif()
