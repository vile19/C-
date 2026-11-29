#include <iostream>
#include <memory>
using namespace std;

int main(){
    unique_ptr<int> first = make_unique<int>(750);
    unique_ptr<int> second;

    second = std::move(first);

    if (first == nullptr){

        cout<<"first is empty"<< endl;
    }
        cout << "second owns: " << *second << endl;

    return 0;
}