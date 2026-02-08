cmake_minimum_required(VERSION 3.16)
project(TimeManagerServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenSSL REQUIRED)
find_package(PostgreSQL REQUIRED)

include_directories(
    ${CMAKE_SOURCE_DIR}/include
    ${OPENSSL_INCLUDE_DIR}
    ${PostgreSQL_INCLUDE_DIRS}
)

set(SOURCES
    src/main.cpp
    src/Config.cpp
    src/Database.cpp
    src/Security.cpp
    src/Protocol.cpp
    src/AuthService.cpp
    src/TaskService.cpp
    src/MeetingService.cpp
    src/NoteService.cpp
    src/ReportService.cpp
    src/RequestHandler.cpp
    src/Server.cpp
)

add_executable(server ${SOURCES})

target_link_libraries(server
    ${OPENSSL_LIBRARIES}
    ${PostgreSQL_LIBRARIES}
    pthread
)
