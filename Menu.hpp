#pragma once
#include <string>
#include "Bank.hpp"

// ввод
int readChoice(int maxChoice); // функция для выбора пункта меню от 0 до maxChoice; при ошибке - (-1)
std::string readText(const std::string& prompt); // функция для чтения строки целиком, пропуская пробелы
int readAmount(); // функция для чтения суммы; если ввели не число - выбрасываем ошибку

// меню
void employeeMenu(Bank& bank); // функция которая показывает меню сотрудника и выполняет его команды
void clientMenu(Bank& bank, const std::string& clientId); // функция которая показывает меню клиента и выполняет его команды

// вывод
void printAccount(const Account& acc); // функция, которая показывает счет: владелец, номер, баланс и история операций
void printClientAccounts(const Bank& bank, const Client& client); // функция, которая показывает клиента и все его счета с балансами