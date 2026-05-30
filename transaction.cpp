#include "transaction.h"

Transaction::Transaction(){
    type=new char[1];
    type[0]='\0';
    amount=0;
    date=new char[1];
    date[0]='\0';
}

Transaction::Transaction(const char* type, double amount, const char* date){
    this->type=new char[strlen(type)+1];
    strcpy(this->type, type);
    this->amount=amount;
    this->date=new char[strlen(date)+1];
    strcpy(this->date, date);
}

Transaction::Transaction(const Transaction& other){
    type=new char[strlen(other.type)+1];
    strcpy(type, other.type);
    amount=other.amount;
    date=new char[strlen(other.date)+1];
    strcpy(date, other.date);
}

Transaction& Transaction::operator=(const Transaction& other){
    if(this==&other) {return *this;}
    delete[] type;
    type=new char[strlen(other.type)+1];
    strcpy(type, other.type);
    amount=other.amount;
    delete[] date;
    date=new char[strlen(other.date)+1];
    strcpy(date, other.date);
    return *this;
}

Transaction::~Transaction(){
    delete[] type;
    delete[] date;
}

const char* Transaction::getType() const{
    return type;
}

double Transaction::getAmount() const{
    return amount;
}

const char* Transaction::getDate() const{
    return date;
}

void Transaction::printInfo() const{
    cout<<type<<" "<<amount<<" on: "<<date<<endl;
}

ostream& operator<<(ostream& out, const Transaction& t){
    out<<t.type<<" "<<t.amount<<" on: "<<t.date;
    return out;
}