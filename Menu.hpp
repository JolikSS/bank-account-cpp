#pragma once
#include <string>
#include "Bank.hpp"

// Консольное меню: читает команды пользователя, вызывает методы банка и выводит результат.
// Банк и счета про меню ничего не знают, весь ввод и вывод собран здесь.
class Menu
{
private:
    Bank& bank; // банк, с которым работает меню (ссылка: меню не создает банк, а пользуется им)

    // ввод
    int readChoice(int maxChoice) const; // функция для выбора пункта меню от 0 до maxChoice; при ошибке - (-1)
    std::string readText(const std::string& prompt) const; // функция для чтения строки целиком, пропуская пробелы
    int readAmount() const; // функция для чтения суммы; если ввели не число - выбрасываем ошибку
    AccountType readAccountType() const; // функция, которая спрашивает тип нового счета

    // вывод
    void printAccount(const Account& acc) const; // функция, которая показывает счет: владелец, номер, баланс и история операций
    void printClientAccounts(const Client& client) const; // функция, которая показывает клиента и все его счета с балансами
    void printAllAccounts() const; // функция, которая показывает список всех счетов банка

    // меню
    void employeeMenu(); // функция, которая показывает меню сотрудника и выполняет его команды
    void clientLogin(); // функция для входа клиента по его номеру
    void clientMenu(const std::string& clientId); // функция, которая показывает меню клиента и выполняет его команды

public:
    explicit Menu(Bank& bank); // конструктор: меню запоминает банк (explicit - запрещает неявно превращать Bank в Menu)
    void run(); // функция, которая запускает программу: выбор роли - сотрудник, клиент или выход
};
