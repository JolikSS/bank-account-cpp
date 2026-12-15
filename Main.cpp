#include <iostream>
#include <string>
#include <stdexcept>
#include "Menu.hpp"

int main()
{
    Bank bank; // один банк на весь запуск программы
    int role = -1;

    while (role != 0) // крутимся, пока не выбрали "Выход"
    {
        std::cout << "\nБанк\n"
                  << "1. Войти как сотрудник\n"
                  << "2. Войти как клиент\n"
                  << "0. Выход\n";
        role = readChoice(2);

        if (role == 1)
        {
            employeeMenu(bank);
        }
        else if (role == 2)
        {
            try
            {
                std::string clientId = readText("Номер клиента: ");
                bank.getClient(clientId); // если такого клиента нет, вылетит исключение "Клиент не найден"
                clientMenu(bank, clientId);
            }
            catch (const std::exception& e)
            {
                std::cout << "Ошибка: " << e.what() << "\n";
            }
        }
    }

    std::cout << "Adios\n";
    return 0;
}