#pragma once
#include "account.h"
#include <fstream>
#include <sstream>

class Bank{
private:
    Account** accounts;
    int count;
    int capacity;

public:
    Bank();
    ~Bank();

    void addAccount(Account* acc);
    Account* findAccount(int id) const;
    void transfer(int fromId, int toId, double amount);
    void printAllAccounts() const;
    int getCount() const;
    void removeAccount(int id);
    void saveToFile(const char* filename) const;
    void loadFromFile(const char* filename);
};