#pragma once
#include <iostream>
#include <cstring>
#include <stdexcept>
#include "transaction.h"
using namespace std;

class Account{
protected:
    const int id;
    char* ownerName;
    double balance;
    Transaction* history;
    int historyCount;
    int historyCapacity;

public:
    Account(int id, const char* ownerName, double balance);
    Account(const Account& other);
    Account& operator=(const Account& other);
    virtual ~Account();

    void deposit(double amount);
    void withdraw(double amount);
    void addTransaction(const Transaction& t);

    int getId() const;
    const char* getOwnerName() const;
    double getBalance() const;
    int getHistoryCount() const;
    const Transaction& getTransaction(int index) const;

    virtual void printInfo() const=0;
    virtual const char* getType() const=0;
    virtual double calculateInterest() const=0;

    void setOwnerName(const char* newName);

    void printMonthlySummary() const;
    void transactionsByType(const char* type) const;
    friend ostream& operator<<(ostream& out, const Account& a);
}; 