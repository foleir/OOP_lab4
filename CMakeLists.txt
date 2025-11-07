cmake_minimum_required(VERSION 3.15)
project(Lab04)

# Настройка C++ стандарта
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Явно отключаем PIE
set(CMAKE_POSITION_INDEPENDENT_CODE OFF)

# Включаем директории
include_directories(include)

# Основная программа
add_executable(lab04_main main.cpp
    src/point.cpp
    src/triangle.cpp
    src/square.cpp
    src/rectangle.cpp
    src/array.cpp)

# Настройка GoogleTest
enable_testing()
find_package(GTest REQUIRED)

# Тесты
add_executable(lab04_tests tests/tests.cpp
    src/point.cpp
    src/triangle.cpp
    src/square.cpp
    src/rectangle.cpp
    src/array.cpp)

# Флаги компиляции
target_compile_options(lab04_tests PRIVATE "-fno-pie")
target_link_options(lab04_tests PRIVATE "-no-pie")

# Линковка
target_link_libraries(lab04_tests GTest::gtest GTest::gtest_main pthread)

# Добавление тестов
gtest_add_tests(TARGET lab04_tests)