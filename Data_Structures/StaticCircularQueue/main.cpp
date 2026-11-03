#include <iostream>
using namespace std;
const int CAPACITY = 7;
class CircQueue {
    int size;
    int top;
    int tail;
    int circle[CAPACITY];

  public:
    CircQueue() {
        size = 0;
        top = tail = -1;
    }
    void push_back(int num) {
        if (is_empty()) {
            top = tail = 0;
            circle[tail] = num;
            size++;
        } else if (size == CAPACITY) {
            cout << "The queue capacity is filled" << endl;
            return;
        } else {
            tail = (tail + 1) % CAPACITY;
            circle[tail] = num;
            size++;
        }
    }
    void pop_top() {
        if (is_empty()) {
            cout << "The queue is empty" << endl;
            return;
        }
        if (size == 1) {
            top = tail = -1;
        } else {
            top = (top + 1) % CAPACITY;
        }

        size--;
    }
    bool is_empty() {
        return size == 0;
    }
    int get_top() {
        if (is_empty())
            cout << "The queue is empty" << endl;    
        return circle[top];
    }
    void display(ostream &out) {
        if (is_empty()) {
            out << "The queue is empty" << endl;
            return;
        }
        for (int i = top; i != tail; i = ((i + 1) % CAPACITY)) {
            out << circle[i] << " ";
        }
        out << circle[tail];
    }
};
ostream &operator<<(ostream &out, CircQueue &q) {
    q.display(out);
    return out;
}
int main(){
    CircQueue q;

    for (int i = 1; i <= 7; i++)
        q.push_back(i);

    q.pop_top();
    q.pop_top();

    q.push_back(8);
    q.push_back(9);

    cout << q << endl;
    cout << "Top: " << q.get_top() << endl;
}
