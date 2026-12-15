#include "Menu.hpp"
#include <iostream>
#include <stdexcept>
#include <vector>

//Ввод

int readChoice(int maxChoice)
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

std::string readText(const std::string& prompt)
{
    std::string text;
    std::cout << prompt;
    std::getline(std::cin >> std::ws, text); // пропускаем пробелы и перевод строки, потом читаем всю строку
    return text;
}

int readAmount()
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

// ================= Вывод =================

// функция, которая превращает тип операции в слово для вывода (static - видна только в этом файле)
static std::string transactionName(TransactionType type)
{
    if (type == TransactionType::Deposit)
    {
        return "Пополнение";
    }
    if (type == TransactionType::Withdrawal)
    {
        return "Снятие";
    }
    return "Проценты";
}

// функция, которая спрашивает тип нового счета
static AccountType readAccountType()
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

void printAccount(const Account& acc)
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
        std::string type = transactionName(t.type); // тип операции превращаем в слово
        std::cout << "  " << type << " " << t.amount << " руб., баланс после: " << t.balanceAfter << " руб.\n";
    }
}

void printClientAccounts(const Bank& bank, const Client& client)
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

// ================= Меню сотрудника =================

void employeeMenu(Bank& bank)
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
            else if (choice == 8)
            {
                std::string clientId = readText("Номер клиента: ");
                printClientAccounts(bank, bank.getClient(clientId));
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

// ================= Меню клиента =================

void clientMenu(Bank& bank, const std::string& clientId)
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
                printClientAccounts(bank, bank.getClient(clientId));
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
