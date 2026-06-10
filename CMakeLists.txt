cmake_minimum_required(VERSION 3.16)

# Назва нашого проекту
project(BoardGameWarehouse VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Автоматична генерація мета-об'єктів (для Q_OBJECT), інтерфейсів (.ui) та ресурсів (.qrc)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Пошук модулів Qt (ОБОВ'ЯЗКОВО Widgets для інтерфейсу та Sql для SQLite)
find_package(Qt6 COMPONENTS Widgets Sql REQUIRED)

# Список УСІХ файлів проекту. Компілятор повинен знати про кожен .cpp, .h та .ui файл!
add_executable(BoardGameWarehouse
    main.cpp
    mainwindow.h
    mainwindow.cpp
    mainwindow.ui
    loginwindow.h
    loginwindow.cpp
    loginwindow.ui
    databasemanager.h
    databasemanager.cpp
    addgamedialog.h
    addgamedialog.cpp
    addgamedialog.ui
)

# Лінкування системних бібліотек Qt до нашого додатку
target_link_libraries(BoardGameWarehouse PRIVATE
    Qt6::Widgets
    Qt6::Sql
)