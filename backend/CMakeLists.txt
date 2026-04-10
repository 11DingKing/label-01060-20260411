cmake_minimum_required(VERSION 3.16)
project(roguelike VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 源文件
set(SOURCES
    src/main.cpp
    src/Game.cpp
    src/Map.cpp
    src/Player.cpp
    src/Enemy.cpp
    src/Item.cpp
    src/UI.cpp
    src/Utils.cpp
    src/Logger.cpp
)

# 头文件目录
include_directories(${CMAKE_SOURCE_DIR}/include)

# 可执行文件
add_executable(roguelike ${SOURCES})

# Windows 平台链接库
if(WIN32)
    target_link_libraries(roguelike)
endif()

# 安装
install(TARGETS roguelike DESTINATION bin)
