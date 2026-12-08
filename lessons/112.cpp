#include <iostream>
#include <unordered_map>

using namespace std;

int main() {

    unordered_map<int, double> balances = {
        {1001, 5000},
        {1003, 8500},
        {1002, 3000}
    };
    double totalBalance = 0;

    auto it = balances.find(1002);    
    
    if (it != balances.end()) {

        cout << "kitty " << endl;
        it->second += 1500;
        cout << "Balance: " << it->second << endl;

        cout << "----------------------" << endl;

    }


    else {

        cout << "Account not found." << endl;

    } 

        balances[1004] += 4000;

    cout << "--------------------" << endl;

    auto im = balances.find(1001);

    if (im != balances.end()){
        balances.erase(im);
        cout << "Account 1001:removed" << endl;

        cout << "-----------------" << endl;
    }

    for (const auto& account : balances) {
        cout << account.first << " : "
             << account.second << endl;

        cout << "-------------------" << endl;
    }  

    auto is = balances.find(1005);  

    if (is != balances.end()){

        cout << "Account found!" << endl;
        is->second += 1500;
        cout << "Balance: " << is->second << endl;

        cout << "------------------------" << endl;
    }

    else {

        cout << "account 1005 not found" << endl;

        cout << "------------------------" << endl;
    } 
    
    cout << "total accounts: " << balances.size() << endl;

    cout << "------------------------------" << endl;
    for (const auto& account : balances) {  
        totalBalance += account.second;
            
    }
    cout << "total balance: " << totalBalance << endl;

    cout << "------------------" << endl; 

    return 0;
}