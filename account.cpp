#include "account.h"
#include <ctime>

Account::Account(int id, const char* ownerName, double balance): id(id){
    if(ownerName==nullptr){
        throw invalid_argument("Owner name cannot be null");
    }
    if(balance<0){
        throw invalid_argument("Initial balance cannot be negative");
    }
    this->ownerName=new char[strlen(ownerName)+1];
    strcpy(this->ownerName, ownerName);
    this->balance=balance;
    historyCapacity=4;
    historyCount=0;
    history=new Transaction[historyCapacity];
}

Account::Account(const Account& other): id(other.id){
    ownerName=new char[strlen(other.ownerName)+1];
    strcpy(ownerName, other.ownerName);
    balance=other.balance;
    historyCapacity=other.historyCapacity;
    historyCount=other.historyCount;
    history=new Transaction[historyCapacity];
    for(int i=0; i<historyCount; i++){
        history[i]=other.history[i];
    }
}

Account& Account::operator=(const Account& other){
    if(this==&other) return *this;
    delete[] ownerName;
    delete[] history;
    ownerName=new char[strlen(other.ownerName)+1];
    strcpy(ownerName, other.ownerName);
    balance=other.balance;
    historyCapacity=other.historyCapacity;
    historyCount=other.historyCount;
    history=new Transaction[historyCapacity];
    for(int i=0; i<historyCount; i++){
        history[i]=other.history[i];
    }
    return *this;
}

Account::~Account(){
    delete[] ownerName;
    delete[] history;
}

void Account::deposit(double amount){
    if(amount<=0){
        throw invalid_argument("Deposit amount must be positive");
    }
    balance+=amount;
    time_t now=time(0);
    addTransaction(Transaction("deposit", amount, ctime(&now)));
}

void Account::withdraw(double amount){
    if(amount<=0){
        throw invalid_argument("Withdraw amount must be positive");
    }
    if(amount>balance){
        throw out_of_range("Not enough funds");
    }
    balance-=amount;
    time_t now=time(0);
    addTransaction(Transaction("withdraw", amount, ctime(&now)));
}

void Account::addTransaction(const Transaction& t){
    if(historyCount>=historyCapacity){
        int newCapacity=historyCapacity*2;
        Transaction* newHistory=new Transaction[newCapacity];
        for(int i=0; i<historyCount; i++){
            newHistory[i]=history[i];
        }
        delete[] history;
        history=newHistory;
        historyCapacity=newCapacity;
    }
    history[historyCount]=t;
    historyCount++;
}

int Account::getId() const{
    return id;
}

const char* Account::getOwnerName() const{
    return ownerName;
}

double Account::getBalance() const{
    return balance;
}

int Account::getHistoryCount() const{
    return historyCount;
}

const Transaction& Account::getTransaction(int index) const{
    if(index<0||index>=historyCount){
        throw out_of_range("Transaction index out of range");
    }
    return history[index];
}

void Account::setOwnerName(const char* newName){
    if(newName==nullptr){
        throw invalid_argument("Owner name cannot be null");
    }
    delete[] ownerName;
    ownerName=new char[strlen(newName)+1];
    strcpy(ownerName, newName);
}

void Account::printMonthlySummary() const{
    double totalDeposits=0;
    double totalWithdrawals=0;
    int depositCount=0;
    int withdrawCount=0;

    for(int i=0; i<historyCount; i++){
        if(strcmp(history[i].getType(), "deposit")==0){
            totalDeposits+=history[i].getAmount();
            depositCount++;
        }
        else if(strcmp(history[i].getType(), "withdraw")==0){
            totalWithdrawals+=history[i].getAmount();
            withdrawCount++;
        }
    }

    cout<<"Monthly summary for account "<<id<<":"<<endl;
    cout<<"  Total transactions: "<<historyCount<<endl;
    cout<<"  Deposits: "<<depositCount<<" (total: "<<totalDeposits<<")"<<endl;
    cout<<"  Withdrawals: "<<withdrawCount<<" (total: "<<totalWithdrawals<<")"<<endl;
    cout<<"  Current balance: "<<balance<<endl;
}

void Account::transactionsByType(const char* type) const{
    if(type==nullptr){
        throw invalid_argument("Type cannot be null");
    }
    cout<<type<<" transactions for account "<<id<<":"<<endl;
    int found=0;
    for(int i=0; i<historyCount; i++){
        if(strcmp(history[i].getType(),type)==0){
            history[i].printInfo();
            found++;
        }
    }
    if(found==0){
        cout<<" No transactions found"<<endl;
    }
}

ostream& operator<<(ostream& out, const Account& a){
    out<<a.getType()<<" Account ID: "<<a.id<<endl;
    out<<"Owner: "<<a.ownerName<<endl;
    out<<"Balance: "<<a.balance;
    return out;
}