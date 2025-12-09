# Найти Qt Test
find_package(Qt6Test REQUIRED)

# Включить заголовки из src/headers
include_directories(
    ${CMAKE_SOURCE_DIR}/src/headers
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Тест GameLogic
add_executable(TestGameLogic
    sources/TestGameLogic.cpp
    ${CMAKE_SOURCE_DIR}/src/sources/gamelogic.cpp
    ${CMAKE_SOURCE_DIR}/src/sources/ship.cpp

)
target_link_libraries(TestGameLogic Qt6::Core Qt6::Test)

# Тест Ship
add_executable(TestShip
    sources/TestShip.cpp
    ${CMAKE_SOURCE_DIR}/src/sources/ship.cpp

)
target_link_libraries(TestShip Qt6::Core Qt6::Test)
