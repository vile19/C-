#include <iostream>
#include <string>
using namespace std;

class BankAccount {

private:
    string owner;
    double balance;

public:

    string getOwner() {
        return owner;
    }

    double getBalance() {
        return balance;
    }
    
    BankAccount(string name, double initialBalance) {
        owner = name;
        balance = initialBalance;
    }
    
    void setBalance(double newBalance) {

    if (newBalance >= 0) {
        balance = newBalance;
        cout << "Balance updated!" << endl;
    }
    else {
        cout << "Invalid balance!" << endl;
    }

}
    void setOwner(string newOwner){
        if (newOwner != "") {
            owner = newOwner;
            cout << "Owner updated!" << endl;
        }
        else {
            cout << "Invalid owner name!" << endl;
        }
    }
};
int main(){

    BankAccount account1("Zerubabel", 5000);

    account1.setOwner("Merqo");
    account1.setBalance(10000);
    account1.setBalance(-500);

    cout << account1.getOwner() << endl;
    cout << account1.getBalance() << endl;

}


