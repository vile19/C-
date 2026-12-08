#include <iostream>
#include <vector>

using namespace std;

int main() {

    vector<int> balances = {1000, 2500, 1800, 3200, 1500};


    if (balances.empty()) {
        cout << "There are no accounts to process." << endl;
        return 0;
    }


    balances.push_back(2700);
    balances.push_back(2100);
    balances.pop_back();

    cout << "Number of accounts: " << balances.size() << endl;

    int totalBalance = 0;
    int largestBalance = balances[0];


    for (int balance : balances) {
        totalBalance += balance;
        if (balance > largestBalance) {
            largestBalance = balance;
        }
    }

    cout << "Total balance: " << totalBalance << endl;
    cout << "Largest balance: " << largestBalance << endl;

    cout << "All balances:" << endl;
    for (int balance : balances) {
        cout << balance << endl;
    }

    return 0;
}