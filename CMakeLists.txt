cmake_minimum_required(VERSION 4.4)

set(VCPKG_TARGET_TRIPLET "x64-mingw-static" CACHE STRING "Vcpkg target triplet")
set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "Vcpkg toolchain file")
project(consolechat CXX)

set(CMAKE_CXX_STANDARD 26)

find_package(Boost REQUIRED CONFIG COMPONENTS asio)
find_package(unofficial-sqlite3 CONFIG REQUIRED)
find_package(SQLiteCpp CONFIG REQUIRED)

add_executable(server
        server/server_main.cpp
        server/Server.h
        server/Session.h
        client/messenger/DatabaseManager.cpp
        client/messenger/DatabaseManager.h
        server/user/User.h
        server/chat/ChatService.cpp
        server/chat/ChatService.h
        server/chat/Commands.h
)

add_executable(client client/main.cpp
        client/messenger/App.cpp
        client/messenger/App.h
        client/messenger/Messenger.cpp
        client/messenger/Messenger.h
        client/messenger/DatabaseManager.cpp
        client/messenger/DatabaseManager.h
        client/network/network.h
)

# ---- Embed sql/*.sql into a generated header ----
file(GLOB SQL_FILES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/server/storage/sql/*.sql)

set(SQL_HEADER_CONTENT "#pragma once\nnamespace sql {\n")
foreach (sql_file ${SQL_FILES})
    get_filename_component(sql_name ${sql_file} NAME_WE)
    file(READ ${sql_file} sql_content)
    string(APPEND SQL_HEADER_CONTENT
            "inline constexpr const char* ${sql_name} = R\"SQL(${sql_content})SQL\";\n")
    # re-run CMake when a .sql file changes
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${sql_file})
endforeach ()
string(APPEND SQL_HEADER_CONTENT "}\n")

# file(GENERATE) only rewrites the file if the content changed,
# so you don't get a full rebuild on every reconfigure
file(GENERATE OUTPUT ${CMAKE_SOURCE_DIR}/server/storage/generated/consolechat_sql.h
        CONTENT "${SQL_HEADER_CONTENT}")
target_include_directories(client PRIVATE ${CMAKE_SOURCE_DIR}/server/storage/generated)

# Target
target_link_libraries(server PRIVATE Boost::asio unofficial::sqlite3::sqlite3 SQLiteCpp)
target_link_libraries(client PRIVATE Boost::asio unofficial::sqlite3::sqlite3 SQLiteCpp)

if (WIN32)
    target_link_libraries(server PRIVATE ws2_32 mswsock)
    target_link_libraries(client PRIVATE ws2_32 mswsock)
endif ()

