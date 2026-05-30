#pragma once
#include <iostream>
#include <cstring>
using namespace std;

class Transaction{
private:
    char* type;
    double amount;
    char* date;

public:
    Transaction();
    Transaction(const char* type, double amount, const char* date);
    Transaction(const Transaction& other);
    Transaction& operator=(const Transaction& other);
    ~Transaction();

    const char* getType() const;
    double getAmount() const;
    const char* getDate() const;
    void printInfo() const;
    friend ostream& operator<<(ostream& out, const Transaction& t);
};