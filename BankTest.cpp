#include <gtest/gtest.h>
#include "Bank.hpp"
#include <stdexcept>

TEST(BankTest, OpenAccountSetsOwnerAndZeroBalance) // тест на открытие счета: имя владельца и нулевой баланс
{
    Bank bank;
    std::string clientMikhail = bank.registerClient("Mikhail");
    std::string number = bank.openAccount(clientMikhail);
    EXPECT_EQ(number, "40817-1001");
    EXPECT_EQ(bank.getAccount(number).getName(), "Mikhail");
    EXPECT_EQ(bank.getAccount(number).getNumber(), number);
    EXPECT_EQ(bank.getAccount(number).checkBalance(), 0);
}

TEST(BankTest, AccountNumbersDontDuplicate) // тест на то, что номера счетов не повторяются
{
    Bank bank;
    std::string clientMikhail = bank.registerClient("Mikhail");
    std::string first = bank.openAccount(clientMikhail);
    std::string clientRoman = bank.registerClient("Roman");
    std::string second = bank.openAccount(clientRoman);
    EXPECT_NE(first, second);
}

TEST(BankTest, GetMissingAccountThrows) // тест на ошибку, если счета с таким номером не существует
{
    Bank bank;
    EXPECT_THROW(bank.getAccount("40817-9999"), std::runtime_error);
}

TEST(BankTest, DepositAndWithdraw) // тест на пополнение и снятие через банк
{
    Bank bank;
    std::string clientMikhail = bank.registerClient("Mikhail");
    std::string number = bank.openAccount(clientMikhail);
    bank.deposit(number, 100);
    bank.withdraw(number, 30);
    EXPECT_EQ(bank.getAccount(number).checkBalance(), 70);
}

TEST(BankTest, DepositMissingAccountThrows) // тест на пополнение несуществующего счета
{
    Bank bank;
    EXPECT_THROW(bank.deposit("40817-9999", 100), std::runtime_error);
}

TEST(BankTest, SuccessfulTransfer) // тест на успешный перевод
{
    Bank bank;
    std::string clientRoman = bank.registerClient("Roman");
    std::string a = bank.openAccount(clientRoman);
    std::string clientSergei = bank.registerClient("Sergei");
    std::string b = bank.openAccount(clientSergei);
    bank.deposit(a, 1000);
    bank.transfer(a, b, 300);
    EXPECT_EQ(bank.getAccount(a).checkBalance(), 700);
    EXPECT_EQ(bank.getAccount(b).checkBalance(), 300);
}

TEST(BankTest, TransferNotEnoughMoneyChangesNothing) // тест на перевод, когда денег не хватает
{
    Bank bank;
    std::string clientRoman = bank.registerClient("Roman");
    std::string a = bank.openAccount(clientRoman);
    std::string clientSergei = bank.registerClient("Sergei");
    std::string b = bank.openAccount(clientSergei);
    bank.deposit(a, 1000);
    EXPECT_THROW(bank.transfer(a, b, 1200), std::runtime_error);
    EXPECT_EQ(bank.getAccount(a).checkBalance(), 1000);
    EXPECT_EQ(bank.getAccount(b).checkBalance(), 0);
}

TEST(BankTest, TransferToMissingAccountChangesNothing) // тест на перевод на несуществующий счет: деньги не списываются
{
    Bank bank;
    std::string clientMikhail = bank.registerClient("Mikhail");
    std::string a = bank.openAccount(clientMikhail);
    bank.deposit(a, 100);
    EXPECT_THROW(bank.transfer(a, "40817-9999", 50), std::runtime_error);
    EXPECT_EQ(bank.getAccount(a).checkBalance(), 100);
}

TEST(BankTest, TransferSmallAmountThrows) // тест на перевод суммы меньше минимальной
{
    Bank bank;
    std::string clientMikhail = bank.registerClient("Mikhail");
    std::string a = bank.openAccount(clientMikhail);
    std::string clientAnna = bank.registerClient("Anna");
    std::string b = bank.openAccount(clientAnna);
    bank.deposit(a, 100);
    EXPECT_THROW(bank.transfer(a, b, 5), std::invalid_argument);
    EXPECT_EQ(bank.getAccount(a).checkBalance(), 100);
    EXPECT_EQ(bank.getAccount(b).checkBalance(), 0);
}

TEST(BankTest, TransferToSameAccountThrows) // тест на перевод самому себе
{
    Bank bank;
    std::string clientMikhail = bank.registerClient("Mikhail");
    std::string a = bank.openAccount(clientMikhail);
    bank.deposit(a, 100);
    EXPECT_THROW(bank.transfer(a, a, 50), std::invalid_argument);
    EXPECT_EQ(bank.getAccount(a).checkBalance(), 100);
}

TEST(BankTest, NoAccountsAtStart) // тест на пустой список счетов в новом банке
{
    Bank bank;
    EXPECT_EQ(bank.getAccountNumbers().size(), 0u);
}

TEST(BankTest, AccountListInOrderOfOpening) // тест на список счетов: номера и владельцы в порядке открытия
{
    Bank bank;
    std::string clientMikhail = bank.registerClient("Mikhail");
    bank.openAccount(clientMikhail);
    std::string clientAnna = bank.registerClient("Anna");
    bank.openAccount(clientAnna);
    std::vector<std::string> numbers = bank.getAccountNumbers();
    ASSERT_EQ(numbers.size(), 2u);
    EXPECT_EQ(numbers[0], "40817-1001");
    EXPECT_EQ(numbers[1], "40817-1002");
    EXPECT_EQ(bank.getAccount(numbers[0]).getName(), "Mikhail");
    EXPECT_EQ(bank.getAccount(numbers[1]).getName(), "Anna");
}

// ===== Клиенты =====

TEST(BankClientTest, FirstClientNumber) // тест: номер первого клиента
{
    Bank bank;
    EXPECT_EQ(bank.registerClient("Mikhail"), "C-1001");
    EXPECT_EQ(bank.getClient("C-1001").getName(), "Mikhail");
}

TEST(BankClientTest, OpenAccountAddsToClient) // тест: открытый счет появляется у клиента, владелец - его имя
{
    Bank bank;
    std::string client = bank.registerClient("Mikhail");
    std::string number = bank.openAccount(client);
    ASSERT_EQ(bank.getClient(client).getAccountNumbers().size(), 1u);
    EXPECT_EQ(bank.getClient(client).getAccountNumbers()[0], number);
    EXPECT_EQ(bank.getAccount(number).getName(), "Mikhail");
}

TEST(BankClientTest, OpenAccountForMissingClientThrows) // тест: несуществующему клиенту счет не открывается
{
    Bank bank;
    EXPECT_THROW(bank.openAccount("C-9999"), std::runtime_error);
    EXPECT_EQ(bank.getAccountNumbers().size(), 0u);
}

TEST(BankClientTest, ClientTransferFromOwnAccount) // тест: клиент переводит со своего счета
{
    Bank bank;
    std::string mikhail = bank.registerClient("Mikhail");
    std::string anna = bank.registerClient("Anna");
    std::string a = bank.openAccount(mikhail);
    std::string b = bank.openAccount(anna);
    bank.deposit(a, 1000);
    bank.clientTransfer(mikhail, a, b, 300);
    EXPECT_EQ(bank.getAccount(a).checkBalance(), 700);
    EXPECT_EQ(bank.getAccount(b).checkBalance(), 300);
}

TEST(BankClientTest, ClientTransferFromForeignAccountThrows) // тест: с чужого счета переводить нельзя, балансы не меняются
{
    Bank bank;
    std::string mikhail = bank.registerClient("Mikhail");
    std::string anna = bank.registerClient("Anna");
    std::string a = bank.openAccount(mikhail);
    std::string b = bank.openAccount(anna);
    bank.deposit(b, 1000);
    EXPECT_THROW(bank.clientTransfer(mikhail, b, a, 300), std::runtime_error);
    EXPECT_EQ(bank.getAccount(a).checkBalance(), 0);
    EXPECT_EQ(bank.getAccount(b).checkBalance(), 1000);
}

// ===== Типы счетов в банке =====

TEST(BankAccountTypesTest, OpenAccountWithType) // тест: банк открывает счет нужного типа
{
    Bank bank;
    std::string client = bank.registerClient("Mikhail");
    EXPECT_EQ(bank.getAccount(bank.openAccount(client)).getType(), "Дебетовый"); // по умолчанию
    EXPECT_EQ(bank.getAccount(bank.openAccount(client, AccountType::Credit)).getType(), "Кредитный");
    EXPECT_EQ(bank.getAccount(bank.openAccount(client, AccountType::Savings)).getType(), "Вклад");
}

TEST(BankAccountTypesTest, NextMonthUpdatesEveryAccount) // тест: nextMonth начисляет проценты каждому счету по его правилам
{
    Bank bank;
    std::string client = bank.registerClient("Mikhail");
    std::string debit = bank.openAccount(client, AccountType::Debit);
    std::string savings = bank.openAccount(client, AccountType::Savings);
    bank.deposit(debit, 12000);
    bank.deposit(savings, 12000);
    bank.nextMonth();
    EXPECT_EQ(bank.getAccount(debit).checkBalance(), 12000);
    EXPECT_EQ(bank.getAccount(savings).checkBalance(), 12120);
}

TEST(BankAccountTypesTest, TransferFromSavingsThrows) // тест: со вклада нельзя перевести, балансы не меняются
{
    Bank bank;
    std::string client = bank.registerClient("Mikhail");
    std::string savings = bank.openAccount(client, AccountType::Savings);
    std::string debit = bank.openAccount(client, AccountType::Debit);
    bank.deposit(savings, 1000);
    EXPECT_THROW(bank.transfer(savings, debit, 500), std::runtime_error);
    EXPECT_EQ(bank.getAccount(savings).checkBalance(), 1000);
    EXPECT_EQ(bank.getAccount(debit).checkBalance(), 0);
}

TEST(BankAccountTypesTest, TransferFromCreditIntoDebt) // тест: с кредитного счета можно перевести больше баланса в пределах лимита
{
    Bank bank;
    std::string client = bank.registerClient("Mikhail");
    std::string credit = bank.openAccount(client, AccountType::Credit);
    std::string debit = bank.openAccount(client, AccountType::Debit);
    bank.transfer(credit, debit, 5000);
    EXPECT_EQ(bank.getAccount(credit).checkBalance(), -5000);
    EXPECT_EQ(bank.getAccount(debit).checkBalance(), 5000);
}
