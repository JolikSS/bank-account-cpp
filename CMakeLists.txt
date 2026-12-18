cmake_minimum_required(VERSION 3.16)
project(BankCourseWork LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # файл для подсветки кода в VS Code

# Модель банка: общая библиотека для консольной программы и тестов
add_library(bank_core STATIC
    Transaction.cpp
    Account.cpp
    AccountTypes.cpp
    Client.cpp
    Bank.cpp
)
target_include_directories(bank_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(bank_core PRIVATE -Wall -Wextra)

# Консольная программа
add_executable(bank_console Main.cpp Menu.cpp)
target_link_libraries(bank_console PRIVATE bank_core)

# Тесты GoogleTest
find_package(GTest REQUIRED)
add_executable(tests AccountTest.cpp BankTest.cpp)
target_link_libraries(tests PRIVATE bank_core GTest::gtest_main)
