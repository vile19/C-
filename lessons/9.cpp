#include <iostream>
#include <string>
using namespace std;

class BankAccount {

private:
    string owner;
    double balance;

public:

   string getOwner(){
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

int main() {

    double amount;

    BankAccount account1("Zerubabel", 5000);
    BankAccount account2("liya", 8500);

    cout << "Account 1" << endl;
    cout << "Owner: " << account1.getOwner() << endl;
    account1.checkBalance();
    account1.deposit(2000);
    account1.deposit(2000);
    account1.deposit(1500);
    account1.deposit(500);
    account1.transfer(account2, 2000);
    
    cout << "Enter withdrawal amount: ";
    cin >> amount;

    account1.withdraw(amount);

    cout << "Account 2" << endl;
    cout << "Owner: " << account2.getOwner() << endl;
    account2.checkBalance();
    account1.deposit(2000);
    account2.deposit(2000);

    return 0;
}