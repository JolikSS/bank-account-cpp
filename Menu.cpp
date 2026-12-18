#include "Menu.hpp"
#include <iostream>
#include <stdexcept>
#include <vector>

Menu::Menu(Bank& bank) : bank(bank) // ссылку можно задать только здесь, в списке инициализации
{
}

// Запуск

void Menu::run()
{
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
            employeeMenu();
        }
        else if (role == 2)
        {
            clientLogin();
        }
    }

    std::cout << "Завершение работы\n";
}

// Ввод

int Menu::readChoice(int maxChoice) const
{
    int choice;
    if (!(std::cin >> choice)) // прочитать число не получилось
    {
        if (std::cin.eof()) // ввод закончился
        {
            return 0; // выходим
        }
        std::cin.clear(); // снимаем с потока состояние ошибки
        std::cin.ignore(10000, '\n'); // выбрасываем неправильный ввод до конца строки
        choice = -1;
    }
    if (choice < 0 || choice > maxChoice)
    {
        std::cout << "Нужно ввести число от 0 до " << maxChoice << "\n";
        return -1;
    }
    return choice;
}

std::string Menu::readText(const std::string& prompt) const
{
    std::string text;
    std::cout << prompt;
    std::getline(std::cin >> std::ws, text); // пропускаем пробелы и перевод строки, потом читаем всю строку
    return text;
}

int Menu::readAmount() const
{
    int amount;
    std::cout << "Сумма: ";
    if (!(std::cin >> amount))
    {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        throw std::invalid_argument("Сумма должна быть числом");
    }
    return amount;
}

AccountType Menu::readAccountType() const
{
    std::cout << "Тип счёта: 1 - дебетовый, 2 - кредитный, 3 - вклад: ";
    int choice = readChoice(3);
    if (choice == 2)
    {
        return AccountType::Credit;
    }
    if (choice == 3)
    {
        return AccountType::Savings;
    }
    if (choice == 1)
    {
        return AccountType::Debit;
    }
    throw std::invalid_argument("Неизвестный тип счёта");
}

// Вывод

void Menu::printAccount(const Account& acc) const
{
    std::cout << "Владелец: " << acc.getName() << "\n"
              << "Номер счёта: " << acc.getNumber() << "\n"
              << "Тип счёта: " << acc.getType() << "\n"
              << "Баланс: " << acc.checkBalance() << " руб.\n"
              << "История операций:\n";
    if (acc.getHistory().empty())
    {
        std::cout << "  операций пока нет\n";
    }
    for (const Transaction& t : acc.getHistory())
    {
        std::cout << "  " << t.getTypeName() << " " << t.getAmount() << " руб., баланс после: " << t.getBalanceAfter() << " руб.\n";
    }
}

void Menu::printClientAccounts(const Client& client) const
{
    std::cout << "Клиент: " << client.getName() << " (" << client.getId() << ")\n";
    if (client.getAccountNumbers().empty())
    {
        std::cout << "  счетов пока нет\n";
    }
    for (const std::string& number : client.getAccountNumbers())
    {
        const Account& acc = bank.getAccount(number);
        std::cout << "  Счёт " << number << " (" << acc.getType() << "): " << acc.checkBalance() << " руб.\n";
    }
}

void Menu::printAllAccounts() const
{
    std::vector<std::string> numbers = bank.getAccountNumbers();
    if (numbers.empty())
    {
        std::cout << "Счетов пока нет\n";
    }
    for (const std::string& number : numbers)
    {
        const Account& acc = bank.getAccount(number);
        std::cout << "Счёт " << number << " - " << acc.getName() << ", " << acc.getType()
                  << ", " << acc.checkBalance() << " руб.\n";
    }
}

// Меню сотрудника

void Menu::employeeMenu()
{
    int choice = -1;
    while (choice != 0)
    {
        std::cout << "\nМеню сотрудника\n"
                  << "1. Зарегистрировать клиента\n"
                  << "2. Открыть счёт клиенту\n"
                  << "3. Пополнить счёт\n"
                  << "4. Снять деньги\n"
                  << "5. Перевести между счетами\n"
                  << "6. Показать счёт и историю\n"
                  << "7. Показать список всех счетов\n"
                  << "8. Показать клиента и его счета\n"
                  << "9. Следующий месяц (начислить проценты)\n"
                  << "0. Назад\n";
        choice = readChoice(9);

        try // если банк бросит исключение, попадем в catch, и меню продолжит работу
        {
            if (choice == 1)
            {
                std::string name = readText("Имя клиента: ");
                std::string clientId = bank.registerClient(name);
                std::cout << "Клиент зарегистрирован, номер: " << clientId << "\n";
            }
            else if (choice == 2)
            {
                std::string clientId = readText("Номер клиента: ");
                AccountType type = readAccountType();
                std::string number = bank.openAccount(clientId, type);
                std::cout << "Счёт открыт, номер: " << number << "\n";
            }
            else if (choice == 3)
            {
                std::string number = readText("Номер счёта: ");
                int amount = readAmount();
                bank.deposit(number, amount);
                std::cout << "Счёт пополнен. Баланс: " << bank.getAccount(number).checkBalance() << " руб.\n";
            }
            else if (choice == 4)
            {
                std::string number = readText("Номер счёта: ");
                int amount = readAmount();
                bank.withdraw(number, amount);
                std::cout << "Деньги сняты. Баланс: " << bank.getAccount(number).checkBalance() << " руб.\n";
            }
            else if (choice == 5)
            {
                std::string sender = readText("Номер счёта отправителя: ");
                std::string recipient = readText("Номер счёта получателя: ");
                int amount = readAmount();
                bank.transfer(sender, recipient, amount);
                std::cout << "Перевод выполнен\n";
            }
            else if (choice == 6)
            {
                std::string number = readText("Номер счёта: ");
                printAccount(bank.getAccount(number));
            }
            else if (choice == 7)
            {
                printAllAccounts();
            }
            else if (choice == 8)
            {
                std::string clientId = readText("Номер клиента: ");
                printClientAccounts(bank.getClient(clientId));
            }
            else if (choice == 9)
            {
                bank.nextMonth();
                std::cout << "Месяц закончился: проценты начислены\n";
            }
        }
        catch (const std::exception& e)
        {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }
}

// Меню клиента

void Menu::clientLogin()
{
    try
    {
        std::string clientId = readText("Номер клиента: ");
        bank.getClient(clientId); // если такого клиента нет, вылетит исключение "Клиент не найден"
        clientMenu(clientId);
    }
    catch (const std::exception& e)
    {
        std::cout << "Ошибка: " << e.what() << "\n";
    }
}

void Menu::clientMenu(const std::string& clientId)
{
    int choice = -1;
    while (choice != 0)
    {
        std::cout << "\nМеню клиента: " << bank.getClient(clientId).getName() << "\n"
                  << "1. Мои счета\n"
                  << "2. История моего счёта\n"
                  << "3. Перевести деньги\n"
                  << "0. Назад\n";
        choice = readChoice(3);

        try // ошибки (чужой счет, нехватка денег) показываются клиенту
        {
            if (choice == 1)
            {
                printClientAccounts(bank.getClient(clientId));
            }
            else if (choice == 2)
            {
                std::string number = readText("Номер счёта: ");
                if (!bank.getClient(clientId).owns(number)) // клиент может смотреть только свои счета
                {
                    throw std::runtime_error("Это не ваш счет");
                }
                printAccount(bank.getAccount(number));
            }
            else if (choice == 3)
            {
                std::string sender = readText("С какого вашего счёта: ");
                std::string recipient = readText("Номер счёта получателя: ");
                int amount = readAmount();
                bank.clientTransfer(clientId, sender, recipient, amount); // банк сам проверит, что счет принадлежит клиенту
                std::cout << "Перевод выполнен. Баланс: " << bank.getAccount(sender).checkBalance() << " руб.\n";
            }
        }
        catch (const std::exception& e)
        {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }
}
