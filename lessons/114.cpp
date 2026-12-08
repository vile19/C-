#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

using namespace std;

int main() {
    const double threshold = 10000.0;
    vector<double> balances = {
        5000, 15000, 7500, 20000, 12000, 30000, 4500
    };

    sort(balances.begin(), balances.end());

    cout << "Account balances (ascending):\n";
    for (double balance : balances) {
        cout << balance << '\n';
    }

    auto richestAccount = max_element(balances.begin(), balances.end());
    if (richestAccount != balances.end()) {
        cout << "Richest account balance: " << *richestAccount << '\n';
    }

    const auto accountsAboveThreshold = count_if(
        balances.begin(), balances.end(),
        [threshold](double balance) { return balance > threshold; }
    );
    cout << "Accounts above threshold (" << threshold << "): "
         << accountsAboveThreshold << '\n';

    const double totalBalance = accumulate(
        balances.begin(), balances.end(), 0.0
    );
    cout << "Total bank balance: " << totalBalance << '\n';

    return 0;
}
