#include <iostream>
#include "savings_account.h"
#include "checking_account.h"
using namespace std;

int main(){
    cout<<"=== Banking System ==="<< endl<<endl;

    cout<<"Creating accounts: "<<endl;
    SavingsAccount s1(1, "Boris Nikolov", 1000.0, 0.05);
    CheckingAccount c1(2, "Sofia Andreeva", 500.0, 200.0, 5.0);

    s1.printInfo();
    cout<<endl;
    c1.printInfo();
    cout<<endl;

    cout<<"Deposit and withdraw: "<<endl;
    s1.deposit(500.0);
    cout<<"After deposit of 500, balance="<<s1.getBalance()<<endl;

    s1.withdraw(200.0);
    cout<<"After withdraw of 200, balance="<<s1.getBalance()<<endl;

    try{
        s1.withdraw(999999.0);
    }catch(const exception& e){
        cout<<"Caught exception: "<<e.what()<<endl;
    }
    cout<<endl;

    cout<<"Interest calculation: "<<endl;
    cout<<"Savings interest: "<<s1.calculateInterest()<<endl;
    cout<<"Checking interest (monthly fee): "<<c1.calculateInterest()<<endl;
    cout<<endl;

    cout<<"Transaction history for account: "<<s1.getId()<<endl;
    for(int i=0; i<s1.getHistoryCount(); i++){
        s1.getTransaction(i).printInfo();
    }
    cout<<endl;

    cout<<"Polymorphism test: "<<endl;
    Account* accounts[2]={&s1, &c1};
    for(int i=0; i<2; i++){
        cout<<"Account "<<accounts[i]->getId()<<" is type: "<<accounts[i]->getType()<<endl;
    }

    return 0;
}