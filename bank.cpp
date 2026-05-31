#include "bank.h"
#include "savings_account.h"
#include "checking_account.h"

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

void Bank::saveToFile(const char* filename) const{
    ofstream file(filename);
    if(!file.is_open()){
        throw runtime_error("Cannot open file");
    }
    for(int i=0; i<count; i++){
        file<<accounts[i]->getType()<<" ";
        file<<accounts[i]->getId()<<" ";
        const char* name=accounts[i]->getOwnerName();
        for(int j=0; name[j]!='\0'; j++){
            if(name[j]==' '){
                file<<'_';
            }
            else{
                file<<name[j];
            }
        }
        file<<" ";
        file<<accounts[i]->getBalance();

        if(strcmp(accounts[i]->getType(),"Savings")==0){
            SavingsAccount* s=(SavingsAccount*)accounts[i];
            file<<" "<<s->getInterestRate();
        }
        else if(strcmp(accounts[i]->getType(),"Checking")==0){
            CheckingAccount* c=(CheckingAccount*)accounts[i];
            file<<" "<<c->getOverdraftLimit()<<" "<<c->getMonthlyFee();
        }
        file<<endl;
    }
    file.close();
}

void Bank::loadFromFile(const char* filename){
    ifstream file(filename);
    if(!file.is_open()){
        throw runtime_error("Cannot open file");
    }
    string line;
    while(getline(file, line)){
        istringstream iss(line);
        string type;
        int id;
        string ownerName;
        double balance;

        iss>>type>>id>>ownerName>>balance;
        for(int j=0; j<(int)ownerName.length(); j++){
            if(ownerName[j]=='_'){
                ownerName[j]=' ';
            }
        }

        if(type=="Savings"){
            double interestRate;
            iss>>interestRate;
            addAccount(new SavingsAccount(id, ownerName.c_str(), balance, interestRate));
        }
        else if(type=="Checking"){
            double overdraftLimit;
            double monthlyFee;
            iss>>overdraftLimit>>monthlyFee;
            addAccount(new CheckingAccount(id, ownerName.c_str(), balance, overdraftLimit, monthlyFee));
        }
    }
    file.close();
}