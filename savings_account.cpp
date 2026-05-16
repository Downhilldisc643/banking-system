#include "savings_account.h"

SavingsAccount::SavingsAccount(int id, const char* ownerName, double balance, double interestRate): Account(id, ownerName, balance){
    if(interestRate<0){
        throw invalid_argument("Interest rate cannot be negative");
    }
    this->interestRate=interestRate;
}

double SavingsAccount::getInterestRate() const{
    return interestRate;
}

void SavingsAccount::printInfo() const{
    cout<<"Savings Account ID: "<<id<<endl;
    cout<<"  Owner: "<<ownerName<<endl;
    cout<<"  Balance: "<<balance<<endl;
    cout<<"  Interest rate: "<<interestRate*100<<"%"<<endl;
}

const char* SavingsAccount::getType() const{
    return "Savings";
}

double SavingsAccount::calculateInterest() const{
    return balance*interestRate;
}