#include <iostream>
#include <vector>

using namespace std;

int main() {
    vector<int> balances = {5000, 7500, 10000, 12000};

    if (!balances.empty()) {
        balances.pop_back();
    }

    if (balances.empty()) {
        cout << "No balances available" << endl;
        return 0;
    }

    cout << "Balances exist:" << endl;
    for (vector<int>::size_type i = 0; i < balances.size(); ++i) {
        cout << balances.at(i) << endl;
    }

    return 0;
}