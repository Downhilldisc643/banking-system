#pragma once
#include "account.h"

class CheckingAccount : public Account{
private:
    double overdraftLimit;
    double monthlyFee;

public:
    CheckingAccount(int id, const char* ownerName, double balance, double overdraftLimit, double monthlyFee);

    double getOverdraftLimit() const;
    double getMonthlyFee() const;

    void printInfo() const override;
    const char* getType() const override;
    double calculateInterest() const override;
};