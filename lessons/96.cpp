#include <iostream>
#include <string>
using namespace std;

class BankAccount {

protected:
    string owner;
    double balance;

public:
    BankAccount(string name, double initialBalance)
        : owner(name), balance(initialBalance) {}

    virtual ~BankAccount() = default;

    virtual void showAccountType() const = 0;

    void checkBalance() const {
        cout << "Balance: " << balance << endl;
    }
};

class SavingsAccount : public BankAccount {

public:
    SavingsAccount(string name, double balance)
        : BankAccount(name, balance) {}

    void showAccountType() const override {
        cout << "Savings Account" << endl;
    }
};

class CurrentAccount : public BankAccount {

public:
    CurrentAccount(string name, double balance)
        : BankAccount(name, balance) {}

    void showAccountType() const override {
        cout << "Current Account" << endl;
    }
};

int main() {
    SavingsAccount savings("biruk", 1000.0);
    CurrentAccount current("Bitanya", 500.0);
    BankAccount* account = &savings;

    account->showAccountType();
    account->checkBalance();
    
    account = &current;
    
    account->showAccountType();
    account->checkBalance();
    
    return 0;
}
