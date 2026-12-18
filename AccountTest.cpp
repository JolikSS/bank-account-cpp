#include <gtest/gtest.h>
#include "AccountTypes.hpp"
#include <memory>
#include <vector>
#include <stdexcept>

TEST(AccountTest, NewAccountHasZeroBalance) // Тест на нулевой баланс при создании нового счета
{
    DebitAccount acc("Михаил", "40817-1001");
    EXPECT_EQ(acc.checkBalance(), 0);
    EXPECT_EQ(acc.getName(), "Михаил");
}

TEST(AccountTest, CheckNumber) // Тест на проверку номера счета
{
    DebitAccount acc("Михаил", "40817-1001");
    EXPECT_EQ(acc.getNumber(), "40817-1001");
}

TEST(AccountTest, WithdrawMoreThanBalanceThrows) // тест на ошибку при снятии суммы > баланс
{
    DebitAccount acc("Mikhail", "40817-1001");
    acc.add(100);
    EXPECT_THROW(acc.withdraw(200), std::runtime_error);
    EXPECT_EQ(acc.checkBalance(), 100);
}

TEST(AccountTest, WithdrawASmallAmount) // тест на снятие суммы < минимальной
{
    DebitAccount acc("Mikhail", "40817-1001");
    acc.add(100);
    EXPECT_THROW(acc.withdraw(5), std::invalid_argument);
    EXPECT_EQ(acc.checkBalance(), 100);
}

TEST(AccountTest, AddASmallAmount) // тест на пополнение суммы < минимальной
{
    DebitAccount acc("Mikhail", "40817-1001");
    EXPECT_THROW(acc.add(5), std::invalid_argument);
    EXPECT_EQ(acc.checkBalance(), 0);
}

TEST(AccountTest, SuccessfulAdd) // тест на успешное пополнение
{
    DebitAccount acc("Mikhail", "40817-1001");
    EXPECT_EQ(acc.checkBalance(), 0);
    acc.add(100000);
    EXPECT_EQ(acc.checkBalance(), 100000);
}

TEST(AccountTest, SuccessfulWithdraw) // тест на успешное снятие
{
    DebitAccount acc("Mikhail", "40817-1001");
    EXPECT_EQ(acc.checkBalance(), 0);
    acc.add(100000);
    acc.withdraw(99999);
    EXPECT_EQ(acc.checkBalance(), 1);
}

TEST(AccountTest, SuccessfulAddMinAmount) // тест на успешное пополнение минимальной суммы
{
    DebitAccount acc("Mikhail", "40817-1001");
    EXPECT_EQ(acc.checkBalance(), 0);
    acc.add(10);
    EXPECT_EQ(acc.checkBalance(), 10);
}

TEST(AccountTest, SuccessfulWithdrawMinAmount) // тест на успешное снятие минимальной суммы
{
    DebitAccount acc("Mikhail", "40817-1001");
    EXPECT_EQ(acc.checkBalance(), 0);
    acc.add(100);
    acc.withdraw(10);
    EXPECT_EQ(acc.checkBalance(), 90);
}

TEST(AccountTest, SuccessfulWithdrawAllBalance) // тест на успешное снятие всего баланса
{
    DebitAccount acc("Mikhail", "40817-1001");
    EXPECT_EQ(acc.checkBalance(), 0);
    acc.add(100);
    EXPECT_EQ(acc.checkBalance(), 100);
    acc.withdraw(100);
    EXPECT_EQ(acc.checkBalance(), 0);
}

TEST(AccountTest, HistoryIsEmpty) // Тест на пустую историю у нового счета
{
    DebitAccount acc("Mikhail", "40817-1001");
    EXPECT_EQ(acc.getHistory().size(), 0u);
}

TEST(AccountTest, AddRecordsHistoryDeposit) // тест на запись операции пополнения в историю
{
    DebitAccount acc("Mikhail", "40817-1001");
    acc.add(100);
    ASSERT_EQ(acc.getHistory().size(), 1u);
    EXPECT_EQ(acc.getHistory()[0].getType(), TransactionType::Deposit);
    EXPECT_EQ(acc.getHistory()[0].getAmount(),100);
    EXPECT_EQ(acc.getHistory()[0].getBalanceAfter(),100);
}

TEST(AccountTest, AddRecordsHistoryWithdrawal) // тест на запись операции снятия в историю
{
    DebitAccount acc("Mikhail", "40817-1001");
    acc.add(100);
    acc.withdraw(50);
    ASSERT_EQ(acc.getHistory().size(), 2u);
    EXPECT_EQ(acc.getHistory()[1].getType(), TransactionType::Withdrawal);
    EXPECT_EQ(acc.getHistory()[1].getAmount(),50);
    EXPECT_EQ(acc.getHistory()[1].getBalanceAfter(),50);
}

TEST(AccountTest, FailedWithdrawNotInHistory) // тест на то, что неудачное снятие не попадает в историю
{
    DebitAccount acc("Mikhail", "40817-1001");
    acc.add(100);
    EXPECT_THROW(acc.withdraw(200), std::runtime_error);
    EXPECT_EQ(acc.getHistory().size(), 1u);
}

TEST(AccountTest, FailedAddNotInHistory) // тест на то, что неудачное пополнение не попадает в историю
{
    DebitAccount acc("Mikhail", "40817-1001");
    EXPECT_THROW(acc.add(5), std::invalid_argument);
    EXPECT_EQ(acc.getHistory().size(), 0u);
}

// ===== Типы счетов =====

TEST(AccountTypesTest, TypeNames) // тест на названия типов счетов
{
    DebitAccount debit("Mikhail", "40817-1001");
    CreditAccount credit("Mikhail", "40817-1002");
    SavingsAccount savings("Mikhail", "40817-1003");
    EXPECT_EQ(debit.getType(), "Дебетовый");
    EXPECT_EQ(credit.getType(), "Кредитный");
    EXPECT_EQ(savings.getType(), "Вклад");
}

TEST(AccountTypesTest, CreditCanGoNegativeWithinLimit) // тест: кредитный счет уходит в минус в пределах лимита
{
    CreditAccount acc("Mikhail", "40817-1001", 1000, 24);
    acc.withdraw(500);
    EXPECT_EQ(acc.checkBalance(), -500);
}

TEST(AccountTypesTest, CreditLimitExceededThrows) // тест: больше лимита снять нельзя, баланс не меняется
{
    CreditAccount acc("Mikhail", "40817-1001", 1000, 24);
    EXPECT_THROW(acc.withdraw(1500), std::runtime_error);
    EXPECT_EQ(acc.checkBalance(), 0);
}

TEST(AccountTypesTest, CreditWithdrawExactlyLimit) // граница: снять ровно весь лимит можно
{
    CreditAccount acc("Mikhail", "40817-1001", 1000, 24);
    EXPECT_NO_THROW(acc.withdraw(1000));
    EXPECT_EQ(acc.checkBalance(), -1000);
}

TEST(AccountTypesTest, CreditInterestOnDebt) // тест: на долг начисляются проценты (24% годовых = 2% в месяц)
{
    CreditAccount acc("Mikhail", "40817-1001", 20000, 24);
    acc.withdraw(10000);
    acc.monthlyUpdate();
    EXPECT_EQ(acc.checkBalance(), -10200);
    ASSERT_EQ(acc.getHistory().size(), 2u);
    EXPECT_EQ(acc.getHistory()[1].getType(), TransactionType::Interest);
    EXPECT_EQ(acc.getHistory()[1].getAmount(),-200);
}

TEST(AccountTypesTest, CreditNoInterestWhenPositive) // тест: если долга нет, проценты не начисляются
{
    CreditAccount acc("Mikhail", "40817-1001");
    acc.add(1000);
    acc.monthlyUpdate();
    EXPECT_EQ(acc.checkBalance(), 1000);
    EXPECT_EQ(acc.getHistory().size(), 1u);
}

TEST(AccountTypesTest, SavingsWithdrawThrows) // тест: со вклада снимать нельзя
{
    SavingsAccount acc("Mikhail", "40817-1001");
    acc.add(1000);
    EXPECT_THROW(acc.withdraw(100), std::runtime_error);
    EXPECT_EQ(acc.checkBalance(), 1000);
}

TEST(AccountTypesTest, SavingsInterest) // тест: на вклад начисляются проценты (12% годовых = 1% в месяц)
{
    SavingsAccount acc("Mikhail", "40817-1001", 12);
    acc.add(12000);
    acc.monthlyUpdate();
    EXPECT_EQ(acc.checkBalance(), 12120);
    EXPECT_EQ(acc.getHistory().back().getType(), TransactionType::Interest);
}

TEST(AccountTypesTest, DebitMonthlyUpdateDoesNothing) // тест: у дебетового счета в конце месяца ничего не меняется
{
    DebitAccount acc("Mikhail", "40817-1001");
    acc.add(1000);
    acc.monthlyUpdate();
    EXPECT_EQ(acc.checkBalance(), 1000);
    EXPECT_EQ(acc.getHistory().size(), 1u);
}

TEST(AccountTypesTest, PolymorphismThroughBasePointer) // тест на полиморфизм: один вызов через Account* - разное поведение
{
    std::vector<std::unique_ptr<Account>> accounts;
    accounts.push_back(std::make_unique<DebitAccount>("A", "1"));
    accounts.push_back(std::make_unique<SavingsAccount>("B", "2", 12));
    for (auto& acc : accounts)
    {
        acc->add(12000);
        acc->monthlyUpdate(); // вызывается версия настоящего типа счета
    }
    EXPECT_EQ(accounts[0]->checkBalance(), 12000); // дебетовый - без изменений
    EXPECT_EQ(accounts[1]->checkBalance(), 12120); // вклад - с процентами
    EXPECT_NO_THROW(accounts[0]->withdraw(100));            // с дебетового снять можно
    EXPECT_THROW(accounts[1]->withdraw(100), std::runtime_error); // со вклада нельзя
}
