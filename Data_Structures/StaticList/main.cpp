#include "myStatList.h"
using namespace std;
ostream& operator<<(ostream& out, myStatList& mylist){
    mylist.display(out);
    return out;
}
int main() {
    myStatList l1;
    l1.push_back(5);
    l1.push_back(15);
    l1.push_back(25);
    cout << l1 << endl;
    l1.insertAt(1, 80);
    cout << l1 << endl;
    l1.pop_back();
    cout << l1 << endl;
    l1.deleteAt(0);
    cout << l1 << endl;
    int val = 0;
    cout << "provide value for searching: ";
    cin >> val;
    if (l1.search(val) != -1) {
        cout << "your item is at index: " << l1.search(val) << endl;
    } else {
        cout << "sorry, your item is not in the list" << endl;
    }
}

