#include <iostream>
#include <map>

using namespace std;

int main() {

    map<int, double> balances;
    double totalBalance = 0;

    balances.insert({1001,5000});
    balances.insert({1002,3000});
    balances.insert({1003,8500});
    balances.insert({1004,7000});
    
    cout << "----------------MERQO BANK TRAIL--------------" << endl;
    
    
    auto it = balances.find(1002);    
    
    if (it != balances.end()) {

        cout << "kitty " << endl;
        it->second += 2000;
        cout << "Balance: " << it->second << endl;

        cout << "----------------------" << endl;

    }


    else {

        cout << "Account not found." << endl;

    } 
    
    auto is = balances.find(1005);  

    if (is != balances.end()){

        cout << "Account found!" << endl;
        is->second += 2000;
        cout << "Balance: " << is->second << endl;

        cout << "------------------------" << endl;
    }

    else {

        cout << "account 1005 not found" << endl;

        cout << "------------------------" << endl;
    }

    for (const auto& account : balances) {
        
        cout << "account: " << account.first << endl;
        cout << "balance: " << account.second << endl;

        cout << "---------------------" << endl;

    }

    cout << "total accounts: " << balances.size() << endl;

    cout << "------------------------------" << endl;
    for (const auto& account : balances) {  
        totalBalance += account.second;
            
    }
    cout << "total balance: " << totalBalance << endl; 

    return 0;
}