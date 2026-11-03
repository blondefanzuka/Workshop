#include <iostream>
using namespace std;
class DynCircQueue {
    int top;
    int tail;
    int capacity;
    int size;
    int *myQueue;
  public:
    DynCircQueue(int capacity)
        : capacity{capacity}, size{0}, top{-1}, tail{-1},
          myQueue{new int[capacity]} {}
    DynCircQueue(DynCircQueue& other){
        capacity = other.capacity;
        size = other.size;
        myQueue = new int[capacity];
        for (int i = 0; i < size; i++)
            myQueue[i] = other.myQueue[(other.top + i) % capacity];
        if (size == 0)
            top = tail = -1;
        else {
            top = 0;
            tail = size - 1;
        }
    }
    ~DynCircQueue() { delete[] myQueue; }
    bool isEmpty() { return size == 0; }
    bool isFull() { return size == capacity; }
    void resize() {
        int* newQueue = new int [2 * capacity];
        for (int i = 0, j = top; i < size; i++, j = (j+1) % capacity){
            newQueue[i] = myQueue[j];
        }
        delete[] myQueue;
        myQueue = newQueue;
        capacity *= 2;
        top = 0;
        tail = size - 1;
    }
    void push_back(int val) {
        if (isEmpty())
            top = 0;
        if (isFull())
            resize();
        tail = (tail+1) % capacity;
        myQueue[tail] = val;
        size++;
    }
    void pop_top() {
        if (isEmpty()){
            cout << "The queue is already empty" << endl;
            return;
        }
        if (size==1)
            top = tail = -1;
        else
            top = (top+1) % capacity;
        size--;
    }
    void display(ostream &out) {
        if (isEmpty()) {
            out << "The queue is empty" << endl;
            return;
        }
        for (int i = top; i != tail; i = (i+1)% capacity)
            out << myQueue[i] << " ";
        out << myQueue[tail] << endl;
    }
    DynCircQueue& operator=(DynCircQueue& other){
        if (this != &other){
            capacity = other.capacity;
            size = other.size;
            delete[] myQueue;
            myQueue = new int[capacity];
            for (int i = 0; i < size; i++)
                myQueue[i] = other.myQueue[(other.top + i) % capacity]; 
            if (size == 0)
                top = tail = -1;
            else {
                top = 0;
                tail = size - 1;
            }
        }
        return *this;
    }
};
ostream &operator<<(ostream &out, DynCircQueue &queue) {
    queue.display(out);
    return out;
}

int main() {
    DynCircQueue c1(3);
    c1.push_back(5);
    c1.push_back(20);
    c1.push_back(30);
    c1.push_back(40);
    c1.push_back(50);
    c1.push_back(60);
    c1.push_back(70);
    cout<<c1;
    c1.pop_top();
    c1.pop_top();
    c1.pop_top();
    cout<<c1;
    c1.push_back(65);
    c1.push_back(75);
    c1.push_back(85);
    c1.push_back(95);
    cout<<c1;
}
