#include <iostream>
#include <cmath>
#include <string>
#include <vector>
#include <limits>
using namespace std;

const int MAX = 100;

class BankAccount {
private:                                  
    string owner;
    double balance;
    double transactions[MAX];             
    int count;

public:
    
    BankAccount(const string &ownerName, double startBalance)
        : owner(ownerName),
          balance(startBalance < 0 ? 0 : startBalance),
          transactions{},
          count(0) {}

    // Getters
    string getOwner() const { return owner; }
    double getBalance() const { return balance; }
    int getTransactionCount() const { return count; }

    bool deposit(double amount) {
        if (amount <= 0) {
            cout << "Invalid amount" << endl;
            return false;
        }
        if (count >= MAX) {
            cout << "Transaction list is full" << endl;
            return false;
        }

        balance += amount;
        transactions[count] = amount;
        count++;
        return true;
    }

    bool withdraw(double amount) {
        if (amount <= 0) {
            cout << "Invalid amount" << endl;
            return false;
        }
        if (amount > balance) {
            cout << "Insufficient balance" << endl;
            return false;
        }
        if (count >= MAX) {
            cout << "Transaction list is full" << endl;
            return false;
        }

        balance -= amount;
        transactions[count] = -amount;
        count++;
        return true;
    }

    
    bool transferTo(BankAccount &other, double amount) {
        if (&other == this) {
            cout << "Cannot transfer to the same account" << endl;
            return false;
        }
        if (amount <= 0) {
            cout << "Invalid amount" << endl;
            return false;
        }
        if (amount > balance) {
            cout << "Insufficient balance" << endl;
            return false;
        }
        if (count >= MAX || other.count >= MAX) {
            cout << "Transaction list is full" << endl;
            return false;
        }

        balance -= amount;
        other.balance += amount;
        transactions[count] = -amount;
        other.transactions[other.count] = amount;
        count++;
        other.count++;
        return true;
    }

    void showStats() const {
        if (count == 0) {
            cout << "\nNo transactions yet" << endl;
            return;
        }

        double totalDeposits = 0;
        double totalWithdrawals = 0;
        double sumAmounts = 0;
        double largest = fabs(transactions[0]);
        double smallest = fabs(transactions[0]);

        cout << "\nTransactions for " << owner << ":" << endl;
        for (int i = 0; i < count; i++) {
            double amount = fabs(transactions[i]);

            if (transactions[i] > 0) {
                cout << i + 1 << ". Deposit    +" << amount << " birr" << endl;
                totalDeposits += amount;
            } else {
                cout << i + 1 << ". Withdrawal -" << amount << " birr" << endl;
                totalWithdrawals += amount;
            }

            sumAmounts += amount;
            if (amount > largest) largest = amount;
            if (amount < smallest) smallest = amount;
        }

        cout << "\nTotal deposits: " << totalDeposits << " birr" << endl;
        cout << "Total withdrawals: " << totalWithdrawals << " birr" << endl;
        cout << "Net total: " << totalDeposits - totalWithdrawals << " birr" << endl;
        cout << "Largest transaction: " << largest << " birr" << endl;
        cout << "Smallest transaction: " << smallest << " birr" << endl;
        cout << "Average transaction: " << sumAmounts / count << " birr" << endl;
    }
};

void showMenu() {
    cout << "\n1. Check balances" << endl;
    cout << "2. Deposit" << endl;
    cout << "3. Withdrawal" << endl;
    cout << "4. Transfer between accounts" << endl;
    cout << "5. View transactions and statistics" << endl;
    cout << "6. Exit" << endl;
    cout << "Enter choice: ";
}

bool readAmount(double &amount) {
    cin >> amount;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid amount" << endl;
        return false;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return true;
}

int chooseAccount(const vector<BankAccount> &accounts, const string &prompt) {
    cout << "\n" << prompt << endl;
    for (size_t i = 0; i < accounts.size(); i++) {
        cout << i + 1 << ". " << accounts[i].getOwner()
             << " (" << accounts[i].getBalance() << " birr)" << endl;
    }
    cout << "Enter account number: ";

    int number;
    cin >> number;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid account" << endl;
        return -1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (number < 1 || number > static_cast<int>(accounts.size())) {
        cout << "Invalid account" << endl;
        return -1;
    }

    return number - 1;
}

int main() {

    vector<BankAccount> accounts;
    accounts.push_back(BankAccount("zerubabel", 5000));
    accounts.push_back(BankAccount("liya", 3000));

    int choice;
    int successfulTransactions = 0;

    do {
        showMenu();
        cin >> choice;

        if (cin.eof()) {
            break;
        }
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        if (choice == 1) {
            cout << endl;
            for (size_t i = 0; i < accounts.size(); i++) {
                cout << accounts[i].getOwner() << ": "
                     << accounts[i].getBalance() << " birr" << endl;
            }
        }
        else if (choice == 2) {
            int index = chooseAccount(accounts, "Deposit into which account?");
            if (index != -1) {
                double amount;
                cout << "Deposit amount: ";
                if (readAmount(amount) && accounts[index].deposit(amount)) {
                    cout << "Successful deposit!" << endl;
                    cout << "New balance: " << accounts[index].getBalance() << " birr" << endl;
                    successfulTransactions++;
                }
            }
        }
        else if (choice == 3) {
            int index = chooseAccount(accounts, "Withdraw from which account?");
            if (index != -1) {
                double amount;
                cout << "Withdrawal amount: ";
                if (readAmount(amount) && accounts[index].withdraw(amount)) {
                    cout << "Successful withdrawal!" << endl;
                    cout << "New balance: " << accounts[index].getBalance() << " birr" << endl;
                    successfulTransactions++;
                }
            }
        }
        else if (choice == 4) {
            int from = chooseAccount(accounts, "Transfer FROM which account?");
            if (from != -1) {
                int to = chooseAccount(accounts, "Transfer TO which account?");
                if (to != -1) {
                    double amount;
                    cout << "Transfer amount: ";
                    if (readAmount(amount) && accounts[from].transferTo(accounts[to], amount)) {
                        cout << "Successful transfer!" << endl;
                        cout << accounts[from].getOwner() << " balance: "
                             << accounts[from].getBalance() << " birr" << endl;
                        cout << accounts[to].getOwner() << " balance: "
                             << accounts[to].getBalance() << " birr" << endl;
                        successfulTransactions++;
                    }
                }
            }
        }
        else if (choice == 5) {
            int index = chooseAccount(accounts, "Show history for which account?");
            if (index != -1) {
                accounts[index].showStats();
            }
        }
        else if (choice == 6) {
            cout << "Thank you for banking with us" << endl;
            cout << "Total successful transactions: " << successfulTransactions << endl;
        }
        else {
            cout << "Invalid choice" << endl;
        }
    } while (choice != 6);

    return 0;
}