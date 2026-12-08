#include <iostream>
#include <unordered_map>

using namespace std;

int main() {

    unordered_map<int, double> balances = {
        {1003, 10000},
        {1001, 5000},
        {1002, 7500},
        {1004, 12000}
    };
    double totalBalance = 0;
    
    
    
    auto it = balances.begin();

    while (it != balances.end()) {

        cout << "Account: " << it->first
             << " | Balance: " << it->second << endl;

        ++it;
    }

    auto is = balances.find(1002);

    if (is != balances.end()) {
        cout << "Account found!" << endl;
        is->second += 2000;
        cout << "Balance: " << is->second << endl;
    }

    else {

        cout << "Account not found." << endl;
    }
    
    auto im = balances.find(1001);

    if (im != balances.end()){
        balances.erase(im);
        cout << "Account 1001:removed" << endl;

        cout << "-----------------" << endl;
    }
    
    it = balances.begin();

    while (it != balances.end()) {

        cout << "Account: " << it->first
             << " | Balance: " << it->second << endl;

        totalBalance += it->second;

        ++it;
    }

    cout << "total accounts: " << balances.size() << endl;
    cout << "total balance: " << totalBalance << endl;

    return 0;
}