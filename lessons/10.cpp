#include <iostream>
using namespace std;

enum class AccountType {
    SAVINGS,
    CHECKING,
    BUSINESS
};


enum class TransactionType {
    DEPOSIT,
    WITHDRAWAL,
    TRANSFER,
    PAYMENT
};

int main() {

    AccountType myAccount = AccountType::SAVINGS;

    if (myAccount == AccountType::SAVINGS) {
        cout << "saving Account" << endl;
    }
    else if(myAccount == AccountType::CHECKING) {
        cout << "checking Account" << endl;
    }
    else{
        cout << "business Account" << endl;
    }

    TransactionType myTransfer = TransactionType::TRANSFER;

    if (myTransfer == TransactionType::DEPOSIT){
        cout << "deposited to the account" << endl;
    }
    else if(myTransfer == TransactionType::WITHDRAWAL) {
        cout << "withdrawal have been successfull" << endl;
    }
    else if(myTransfer == TransactionType::TRANSFER){
        cout << "transfer sucessfull" << endl;
    }
    else{
        cout << "payment sucessfull" << endl;
    }
    
    return 0;
}