cmake_minimum_required(VERSION 3.20)
project(TraderORM LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Компілюємо SQLite3 напряму з локального файлу (працює і з C, і з C++)
add_library(sqlite3 STATIC 
    include/sqlite3.c
)
target_include_directories(sqlite3 PUBLIC 
    include
)

# Головний виконуваний файл проєкту
add_executable(TraderORM
    src/main.cpp
    src/SQLiteTraderRepository.cpp
    src/TestData.cpp
)

target_include_directories(TraderORM
    PRIVATE
    include
)

target_link_libraries(TraderORM
    PRIVATE
    sqlite3
)