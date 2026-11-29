#include <iostream>
#include <memory>
using namespace std;

int main() {
    shared_ptr<int> first = make_shared<int>(500);

    weak_ptr<int> observer = first;

    cout << "Owners: " << first.use_count() << endl;

    if (auto locked = observer.lock()) {
        cout << "Value: " << *locked << endl;
    }

    first.reset();

    if(observer.expired()){

        cout << "the object no longer exists. "<< endl;
    }

    return 0;
}