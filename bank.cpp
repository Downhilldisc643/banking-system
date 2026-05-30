#include "bank.h"

Bank::Bank(){
    capacity=4;
    count=0;
    accounts=new Account*[capacity];
}

Bank::~Bank(){
    for(int i=0; i<count; i++){
        delete accounts[i];
    }
    delete[] accounts;
}

void Bank::addAccount(Account* acc){
    if(acc==nullptr){
        throw invalid_argument("Account pointer cannot be empty");
    }
    for(int i=0; i<count; i++){
        if(accounts[i]->getId()==acc->getId()){
            throw invalid_argument("Account with this ID already exists");
        }
    }
    if(count>=capacity){
        int newCapacity=capacity*2;
        Account** newAccounts=new Account*[newCapacity];
        for(int i=0; i<count; i++){
            newAccounts[i]=accounts[i];
        }
        delete[] accounts;
        accounts=newAccounts;
        capacity=newCapacity;
    }
    accounts[count]=acc;
    count++;
}

Account* Bank::findAccount(int id) const{
    for(int i=0; i<count; i++){
        if(accounts[i]->getId() == id){
            return accounts[i];
        }
    }
    throw out_of_range("Account with this ID not found");
}

void Bank::transfer(int fromId, int toId, double amount){
    if(fromId==toId){
        throw invalid_argument("Cannot transfer to the same account");
    }
    Account* from=findAccount(fromId);
    Account* to=findAccount(toId);
    from->withdraw(amount);
    to->deposit(amount);
}

void Bank::printAllAccounts() const{
    for(int i=0; i<count; i++){
        accounts[i]->printInfo();
        cout<<endl;
    }
}

int Bank::getCount() const{
    return count;
}

void Bank::removeAccount(int id){
    for(int i=0; i<count; i++){
        if(accounts[i]->getId()==id){
            delete accounts[i];
            for(int j=i; j<count-1; j++){
                accounts[j]=accounts[j+1];
            }
            count--;
            return;
        }
    }
    throw out_of_range("Account with this ID cannot be found");
}