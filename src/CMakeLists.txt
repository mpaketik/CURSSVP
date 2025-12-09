cmake_minimum_required(VERSION 3.16)

set(CMAKE_CXX_STANDARD 17)

# ОТКЛЮЧАЕМ AUTOMOC
set(CMAKE_AUTOMOC OFF)
set(CMAKE_AUTOUIC OFF)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

# Файлы
add_executable(SeaBattle
    main.cpp
    sources/gameboard.cpp
    sources/gamelogic.cpp
    sources/ship.cpp
    sources/mainwindow.cpp
)

# Ключевое: ВКЛЮЧАЕМ ПУТИ ДО add_executable!
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/headers      # src/headers
    ${CMAKE_CURRENT_SOURCE_DIR}              # src/
    ${CMAKE_CURRENT_BINARY_DIR}              # build/src/
)

# Генерируем MOC файлы
qt6_wrap_cpp(MOC_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/headers/mainwindow.h
    ${CMAKE_CURRENT_SOURCE_DIR}/headers/gameboard.h
)

# Генерируем UI
qt6_wrap_ui(UI_HEADERS ${CMAKE_CURRENT_SOURCE_DIR}/ui/mainwindow.ui)

# Добавляем сгенерированные файлы
target_sources(SeaBattle PRIVATE ${MOC_FILES} ${UI_HEADERS})

# Линкуем
target_link_libraries(SeaBattle Qt6::Core Qt6::Widgets)
