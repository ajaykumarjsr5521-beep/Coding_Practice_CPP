// Q3. Keep data private and change it only through member functions
#include <iostream>
#include <string>
using namespace std;

class BankAccount{
    string owner;
    double balance;
public:
    BankAccount(string o, double b){
        owner = o;
        balance = b;
    }
    bool deposit(double amount){
        if(amount <= 0)
            return false;
        balance += amount;
        return true;
    }
    bool withdraw(double amount){
        if(amount <= 0 || amount > balance)
            return false;
        balance -= amount;
        return true;
    }
    double getBalance() const{
        return balance;
    }
    void display() const{
        cout<<"Owner: "<<owner<<", Balance: "<<balance<<endl;
    }
};

int main(){
    BankAccount a1("Ajay", 1000);
    a1.deposit(500);
    a1.display();

    if(!a1.withdraw(2000))
        cout<<"Cannot withdraw 2000, balance is only "<<a1.getBalance()<<endl;

    a1.withdraw(300);
    a1.display();
    return 0;
}
