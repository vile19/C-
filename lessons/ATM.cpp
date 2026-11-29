#include <iostream>
#include <cmath>
#include <string>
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
    cout << "\n1. Check balance" << endl;
    cout << "2. Deposit" << endl;
    cout << "3. Withdrawal" << endl;
    cout << "4. Transfer to the other account" << endl;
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

BankAccount* chooseAccount(BankAccount &a, BankAccount &b) {
    cout << "Which account?" << endl;
    cout << "1. " << a.getOwner() << endl;
    cout << "2. " << b.getOwner() << endl;
    cout << "Enter account number: ";

    int number;
    cin >> number;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid account" << endl;
        return nullptr;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (number == 1) return &a;
    if (number == 2) return &b;

    cout << "Invalid account" << endl;
    return nullptr;
}

int main() {
    // Two accounts, each created by the constructor
    BankAccount account1("zerubabel", 5000);
    BankAccount account2("liya", 3000);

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
            cout << "\n" << account1.getOwner() << ": " << account1.getBalance() << " birr" << endl;
            cout << account2.getOwner() << ": " << account2.getBalance() << " birr" << endl;
        }
        else if (choice == 2) {
            BankAccount *acc = chooseAccount(account1, account2);
            if (acc != nullptr) {
                double amount;
                cout << "Deposit amount: ";
                if (readAmount(amount) && acc->deposit(amount)) {
                    cout << "Successful deposit!" << endl;
                    cout << "New balance: " << acc->getBalance() << " birr" << endl;
                    successfulTransactions++;
                }
            }
        }
        else if (choice == 3) {
            BankAccount *acc = chooseAccount(account1, account2);
            if (acc != nullptr) {
                double amount;
                cout << "Withdrawal amount: ";
                if (readAmount(amount) && acc->withdraw(amount)) {
                    cout << "Successful withdrawal!" << endl;
                    cout << "New balance: " << acc->getBalance() << " birr" << endl;
                    successfulTransactions++;
                }
            }
        }
        else if (choice == 4) {
            cout << "Transfer FROM:" << endl;
            BankAccount *from = chooseAccount(account1, account2);
            if (from != nullptr) {
                BankAccount *to = (from == &account1) ? &account2 : &account1;

                double amount;
                cout << "Transfer amount to " << to->getOwner() << ": ";
                if (readAmount(amount) && from->transferTo(*to, amount)) {
                    cout << "Successful transfer!" << endl;
                    cout << from->getOwner() << " balance: " << from->getBalance() << " birr" << endl;
                    cout << to->getOwner() << " balance: " << to->getBalance() << " birr" << endl;
                    successfulTransactions++;
                }
            }
        }
        else if (choice == 5) {
            BankAccount *acc = chooseAccount(account1, account2);
            if (acc != nullptr) {
                acc->showStats();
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