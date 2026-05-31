#include <iostream>
#include "savings_account.h"
#include "checking_account.h"
#include "bank.h"
using namespace std;

int main(){
    cout<<"=== Banking System ==="<< endl<<endl;

    cout<<"Creating accounts: "<<endl;
    SavingsAccount s1(1, "Boris Nikolov", 1000.0, 0.05);
    CheckingAccount c1(2, "Sofia Andreeva", 500.0, 200.0, 5.0);

    cout<<s1<<endl;
    cout<<endl;
    cout<<c1<<endl;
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
        cout<<s1.getTransaction(i)<<endl;
    }
    cout<<endl;

    cout<<"Polymorphism test: "<<endl;
    Account* accounts[2]={&s1, &c1};
    for(int i=0; i<2; i++){
        cout<<"Account "<<accounts[i]->getId()<<" is type: "<<accounts[i]->getType()<<endl;
    }

    cout<<"Bank operations: "<<endl;
    Bank bank;
    bank.addAccount(new SavingsAccount(10, "Alexander Nikolov", 2000.0, 0.04));
    bank.addAccount(new CheckingAccount(20, "Elena Vrabcheva", 1500.0, 300.0, 3.0));

    cout<<"Bank has "<<bank.getCount()<<" accounts"<<endl;

    cout<<endl;
    cout<<"Before transfer: "<<endl;
    cout<<*bank.findAccount(10)<<endl;
    cout<<*bank.findAccount(20)<<endl;
    cout<<endl;

    bank.transfer(10, 20, 500.0);

    cout<<"After transfering 500 from ID10 to ID20: "<<endl;
    cout<<*bank.findAccount(10)<<endl;
    cout<<*bank.findAccount(20)<<endl;

    cout<<endl;
    cout<<"Removing account: "<<endl;
    bank.removeAccount(10);
    cout<<"Bank now has "<<bank.getCount()<<" accounts"<<endl;

    cout<<endl;
    cout<<"Update owner name: "<<endl;
    s1.setOwnerName("Nikolaj Borisov");
    cout<<s1<<endl;

    cout<<endl;
    cout<<"Monthly summary: "<<endl;
    s1.printMonthlySummary();

    cout<<endl;
    cout<<"Filter transactions: "<<endl;
    s1.transactionsByType("deposit");
    s1.transactionsByType("withdraw");

    cout<<endl;
    cout<<"Saving bank to file: "<<endl;
    bank.addAccount(new SavingsAccount(10, "Alexander Nikolov", 1500.0, 0.04));
    bank.saveToFile("bank_data.txt");
    cout<<"Bank saved to bank_data.txt"<<endl;

    cout<<endl;
    cout<<"Loading bank from file: "<<endl;
    Bank bank2;
    bank2.loadFromFile("bank_data.txt");
    cout<<"Loaded "<<bank2.getCount()<<" accounts"<<endl;
    bank2.printAllAccounts();
    return 0;
}