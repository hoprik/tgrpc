cmake_minimum_required(VERSION 3.10)
project(tgrpc)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(CURL REQUIRED)

set(Td_DIR "/home/hoprik/td/tdlib/lib/cmake/Td")
find_package(Td 1.8.52 REQUIRED)

link_directories(${PROJECT_SOURCE_DIR}/discord-rpc/linux-static/lib)

include_directories(${PROJECT_SOURCE_DIR}/discord-rpc/linux-static/include)

add_executable(tgrpc main.cpp tg_api.cpp tg_api.h
        interface_api.cpp
        interface_api.h)

target_link_libraries(tgrpc
        PRIVATE
        discord-rpc
        Td::TdStatic
        CURL::libcurl
)