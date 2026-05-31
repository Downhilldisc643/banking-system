#include <iostream>
#include <string>
#include "savings_account.h"
#include "checking_account.h"
#include "bank.h"
using namespace std;

void menu(Bank& bank){
    int choice;
    while(true){
        cout<<endl;
        cout<<"=== Menu ==="<<endl;
        cout<<"(1) Add savings account"<<endl;
        cout<<"(2) Add checking account"<<endl;
        cout<<"(3) Deposit"<<endl;
        cout<<"(4) Withdraw"<<endl;
        cout<<"(5) Transfer"<<endl;
        cout<<"(6) Show all accounts"<<endl;
        cout<<"(7) Show transaction history"<<endl;
        cout<<"(8) Save to file"<<endl;
        cout<<"(9) Load from file"<<endl;
        cout<<"(0) Exit"<<endl;
        cout<<"Choice: ";
        string input;
        cin>>input;
        try{
            choice=stoi(input);
        }
        catch(const exception& e){
            cout<<"Invalid choice, please enter a number"<<endl;
            continue;
        }

        try{
            if(choice==0){
                break;
            }
            else if(choice==1){
                int id;
                char name[100];
                double balance, rate;
                cout<<"ID: "; cin>>id;
                cout<<"Owner name (use '_' instead of space): "; cin>>name;
                cout<<"Initial balance: "; cin>>balance;
                cout<<"Interest rate: "; cin>>rate;
                bank.addAccount(new SavingsAccount(id, name, balance, rate));
                cout<<"Account added"<<endl;
            }
            else if(choice==2){
                int id;
                char name[100];
                double balance, overdraft, fee;
                cout<<"ID: "; cin>>id;
                cout<<"Owner name (use '_' instead of space): "; cin>>name;
                cout<<"Initial balance: "; cin>>balance;
                cout<<"Overdraft limit: "; cin>>overdraft;
                cout<<"Monthly fee: "; cin>>fee;
                bank.addAccount(new CheckingAccount(id, name, balance, overdraft, fee));
                cout<<"Account added"<<endl;
            }
            else if(choice==3){
                int id;
                double amount;
                cout<<"Account ID: "; cin>>id;
                cout<<"Amount: "; cin>>amount;
                bank.findAccount(id)->deposit(amount);
                cout<<"Deposit successful"<<endl;
            }
            else if(choice==4){
                int id;
                double amount;
                cout<<"Account ID: "; cin>>id;
                cout<<"Amount: "; cin>>amount;
                bank.findAccount(id)->withdraw(amount);
                cout<<"Withdraw successful"<<endl;
            }
            else if(choice==5){
                int from, to;
                double amount;
                cout<<"From ID: "; cin>>from;
                cout<<"To ID: "; cin>>to;
                cout<<"Amount: "; cin>>amount;
                bank.transfer(from, to, amount);
                cout<<"Transfer successful"<<endl;
            }
            else if(choice==6){
                bank.printAllAccounts();
            }
            else if(choice==7){
                int id;
                cout<<"Account ID: "; cin>>id;
                Account* a=bank.findAccount(id);
                for(int i=0; i<a->getHistoryCount(); i++){
                    cout<<a->getTransaction(i)<<endl;
                }
            }
            else if(choice==8){
                char filename[100];
                cout<<"Filename: "; cin>>filename;
                bank.saveToFile(filename);
                cout<<"Saved"<<endl;
            }
            else if(choice==9){
                char filename[100];
                cout<<"Filename: "; cin>>filename;
                bank.loadFromFile(filename);
                cout<<"Loaded"<<endl;
            }
            else{
                cout<<"Invalid choice"<<endl;
            }
        }
        catch(const exception& e){
            cout<<"Error: "<<e.what()<<endl;
        }
    }
}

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

    cout<<endl;
    cout<<"Starting interactive menu: "<<endl;
    menu(bank);
    return 0;
}