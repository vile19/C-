#include <iostream>
#include <memory>
using namespace std;

int main() {
    shared_ptr<int> first = make_shared<int>(1000);

    shared_ptr<int> second = first;

    shared_ptr<int> third = second;

    cout << *first << endl;
    cout << *second << endl;
    cout << *third << endl;

    cout << "Owners: " << first.use_count() << endl;

    return 0;
}