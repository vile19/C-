#include <iostream>
#include <memory>
using namespace std;

int main(){

    unique_ptr<int> number = make_unique<int>(500);

    *number = 1000;

    cout << *number << endl;

    return 0;
}