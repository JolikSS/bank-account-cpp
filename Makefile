# Собрать всё
all: main tests

# Собрать программу
main:
	g++ -std=c++17 Transaction.cpp Account.cpp AccountTypes.cpp Bank.cpp Client.cpp Menu.cpp Main.cpp -o main

# Собрать тесты
tests:
	g++ -std=c++17 Transaction.cpp Account.cpp AccountTypes.cpp Bank.cpp Client.cpp AccountTest.cpp BankTest.cpp -o tests -lgtest_main -lgtest -pthread

# Собрать и запустить программу
run: main
	./main.exe

# Собрать и запустить тесты
test: tests
	./tests.exe

.PHONY: all main tests run test
