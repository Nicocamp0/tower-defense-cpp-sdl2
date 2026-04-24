cmake_minimum_required(VERSION 3.16)
project(TowerDefense LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL2 REQUIRED)

add_executable(${PROJECT_NAME}
    src/towers/AntiairTower.cpp
    src/enemies/ArmoredEnemy.cpp
    src/towers/CannonTower.cpp
    src/towers/BasicTower.cpp
    src/enemies/FastEnemy.cpp
    src/towers/FreezingTower.cpp
    src/enemies/HeliEnemy.cpp
    src/enemies/JetEnemy.cpp
    src/main.cpp
    src/enemies/Enemy.cpp
    src/core/Game.cpp
    src/core/Map.cpp
    src/projectiles/Projectile.cpp
    src/enemies/RegularEnemy.cpp
    src/towers/SniperTower.cpp
    src/enemies/StrongEnemy.cpp
    src/towers/Tower.cpp
    src/core/Tile.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE src)

target_link_libraries(${PROJECT_NAME} PRIVATE SDL2::SDL2)
target_include_directories(${PROJECT_NAME} PRIVATE src)
