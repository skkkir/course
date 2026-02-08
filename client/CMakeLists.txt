cmake_minimum_required(VERSION 3.16)
project(TimeManagerClient)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

include_directories(${CMAKE_SOURCE_DIR}/include)

set(SOURCES
    src/main.cpp
    src/NetworkClient.cpp
    src/UIComponents.cpp
    src/Application.cpp
    src/LoginScreen.cpp
    src/RegisterScreen.cpp
    src/MainScreen.cpp
    src/TasksScreen.cpp
    src/MeetingsScreen.cpp
    src/NotesScreen.cpp
    src/ReportsScreen.cpp
)

add_executable(client ${SOURCES})

target_link_libraries(client
    sfml-graphics
    sfml-window
    sfml-system
)
