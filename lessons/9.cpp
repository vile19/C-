#include <iostream>
#include <string>
#include <vector>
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
        if (amount <= 0) {
            cout << "Invalid deposit amount" << endl;
            return;
        }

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

            if (this == &receiver) {
                cout << "Cannot transfer to the same account" << endl;
                return;
            }

            receiver.balance = receiver.balance + amount;
            balance = balance - amount;
            cout << "Transfer amount: " << amount << endl;
        }
        else{
            cout << "unable to transfer " << endl;
        }
    }
};

class Bank{
    private:
        vector<BankAccount> accounts;
        public:
        void addAccount(string name, double balance){
            
            accounts.push_back(BankAccount(name , balance));
        }
        void displayAccounts() {
            for (int i = 0; i < accounts.size(); i++){
                cout << accounts[i].getOwner() << " - ";
                cout << accounts[i].getBalance() << endl;
                
            }
        }
        void findAccount(string name){

            bool found = false;

            for (int i = 0; i < accounts.size(); i++){
                if (accounts[i].getOwner() == name) {
                    cout << accounts[i].getOwner() << " - ";
                    cout << accounts[i].getBalance() << endl;
                    found = true;
                }
            }

            if (!found) {
                cout << "Account not found: " << name << endl;
            }
        }

        void DepositToAccount(const string& name, double amount) {
            for (int i = 0; i < accounts.size(); ++i) {
                if (accounts[i].getOwner() == name) {
                    accounts[i].deposit(amount);
                    return;
                }
            }
            cout << "Account not found: " << name << endl;
        }
        void WithdrawFromAccount(const string& name, double amount) {
            for (int i = 0; i < accounts.size(); i++) {
                if (accounts[i].getOwner() == name) {
                    accounts[i].withdraw(amount);
                    return;
                }
            }    
           
                cout << "Account not found: " << name << endl;
        }
        void transferBetweenAccounts(
            const string& sender,
            const string& receiver,
            double amount
        ){
            int senderIndex = -1;
            int receiverIndex = -1;
    
            for (int i = 0; i < accounts.size(); ++i) {
                if (accounts[i].getOwner() == sender) {
                    senderIndex = i;
                }
                if (accounts[i].getOwner() == receiver) {
                    receiverIndex = i;
                }
            }
    
            if (senderIndex == -1) {
                cout << "Sender account not found: " << sender << endl;
            }
            if (receiverIndex == -1) {
                cout << "Receiver account not found: " << receiver << endl;
            }
            if (senderIndex == -1 || receiverIndex == -1) {
                return;
            }
            if (senderIndex == receiverIndex) {
                cout << "Same account can't transfer: " << sender << endl;
                return;
            }
            accounts[senderIndex].transfer(accounts[receiverIndex], amount);            
        }

        double getTotalBalance() {
            double total = 0;
            for (int i = 0; i < accounts.size(); ++i) {
                total += accounts[i].getBalance();
            }
            return total;
        }
};

int main() {

    double amount;
    Bank myBank;
    
    myBank.addAccount("david", 5000);
    myBank.addAccount("kitty", 3000);
    myBank.addAccount("unknown", 4000);
    myBank.transferBetweenAccounts("david", "kitty", 1000);
    myBank.transferBetweenAccounts("unknown", "kitty", 500);
    myBank.transferBetweenAccounts("david", "david", 1000);
    
    myBank.displayAccounts();
    cout << "Total balance: " << myBank.getTotalBalance() << endl;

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