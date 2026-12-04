#include <iostream>
#include <string>
using namespace std;

class BankAccount {

protected:
    string owner;
    double balance;

public: 
    
    string getOwner(){
    return owner;
    }

    BankAccount(string name, double initialBalance) {
        owner = name;
        balance = initialBalance;
    }

    virtual ~BankAccount() = default;

    virtual void showAccountType() const {
        cout << "Account type: Bank account" << endl;
    }

    void checkBalance() {
        cout << "Balance: " << balance << endl;
    }
};

class SavingsAccount : public BankAccount {

public:
    double interestRate;

    SavingsAccount(string name, double initialBalance, double rate)
        : BankAccount(name, initialBalance) {

        interestRate = rate;
    }

    void showAccountType() const override {
        cout << "Account type: Savings account" << endl;
    }

    void showInterestRate() {
        cout << "Interest rate: " << interestRate << "%" << endl;
    }
};
        virtual void showAccountType() const = 0;
class CurrentAccount : public BankAccount {

private:
    double overdraftLimit;

public:
    CurrentAccount(string name, double initialBalance, double limit)
        : BankAccount(name, initialBalance), overdraftLimit(limit) {
    }

    void showAccountType() const override {
        cout << "Account type: Current account" << endl;
    }

    void showOverdraftLimit() {
        cout << "Overdraft limit: " << overdraftLimit << " birr" << endl;
    }

};

int main() {

    SavingsAccount savings("David", 5000, 5);
    BankAccount* account = &savings;

    cout << "Owner: " << account->getOwner() << endl;

    account->showAccountType();
    account->checkBalance();
    savings.showInterestRate();

    CurrentAccount Current("Kitty", 8000, 2000);
    account = &Current;

    cout << "Owner: " << account->getOwner() << endl;
    account->showAccountType();
    account->checkBalance();
    Current.showOverdraftLimit();

    return 0;
}
