#include <iostream>
using namespace std;

int main(){
    int age = 19;
    int* number = new int(100);

    cout <<"age: "<< age << endl;

    cout << "number: "<< *number << endl;
    
    *number = 200;
    
    
    cout << "updated number: " << *number << endl;
    
    
    delete number;
    number = nullptr;


    return 0;

}