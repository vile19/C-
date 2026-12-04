#include <iostream>
#include <string>
using namespace std;

class BankAccount {

    private:
        

    public:
    tring getOwner(){
        return owner;
   }
   double getBalance(){
        return balance;
   }

    BankAccount(string name, double initialBalance) {

        owner = name;
        balance = initialBalance;

    }

    void checkBalance() {
        cout << "Balance: " << getBalance() << endl;
    }
    void deposit(double amount){
        balance = balance + amount;

        cout << "updated balance: " << balance << endl;
    }
    void withdraw(double amount){

        if(amount > 0 && amount <= balance){ 
            balance = balance - amount;
            cout << "updated balance: " << balance << endl;
        }
        else{
            cout << "Invalid withdrawal or insufficient balance" << endl;
        }

        
    }
    void transfer(BankAccount &receiver, double amount){

        if(amount > 0 && amount <= balance){

            receiver.balance = receiver.balance + amount;
            balance = balance - amount;
            cout << "transfer amount: " << endl;
        }
        else{
            cout << "unable to transfer " << endl;
        }
    }
};
int main(){

    accounts.push_back(BankAccount("Abebe", 5000));
    accounts.push_back(BankAccount("Sara", 3000));

    return 0;
}