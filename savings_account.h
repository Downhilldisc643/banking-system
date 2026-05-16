#pragma once
#include "account.h"

class SavingsAccount : public Account{
private:
    double interestRate;

public:
    SavingsAccount(int id, const char* ownerName, double balance, double interestRate);

    double getInterestRate() const;

    void printInfo() const override;
    const char* getType() const override;
    double calculateInterest() const override;
};