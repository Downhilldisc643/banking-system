#include "checking_account.h"

CheckingAccount::CheckingAccount(int id, const char* ownerName, double balance, double overdraftLimit, double monthlyFee): Account(id, ownerName, balance){
    if(overdraftLimit<0){
        throw invalid_argument("Overdraft limit cannot be negative");
    }
    if(monthlyFee<0){
        throw invalid_argument("Monthly fee cannot be negative");
    }
    this->overdraftLimit=overdraftLimit;
    this->monthlyFee=monthlyFee;
}

double CheckingAccount::getOverdraftLimit() const{
    return overdraftLimit;
}

double CheckingAccount::getMonthlyFee() const{
    return monthlyFee;
}

void CheckingAccount::printInfo() const{
    cout<<"Checking Account ID: "<<id<<endl;
    cout<<"  Owner: "<<ownerName<<endl;
    cout<<"  Balance: "<<balance<<endl;
    cout<<"  Overdraft limit: "<<overdraftLimit<<endl;
    cout<<"  Monthly fee: "<<monthlyFee<<endl;
}

const char* CheckingAccount::getType() const{
    return "Checking";
}

double CheckingAccount::calculateInterest() const{
    return -monthlyFee;
}