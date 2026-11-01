#include <iostream>
#include <stdexcept>
using namespace std;
const int CAPACITY = 20;
typedef int mytype;
class Stack {
    int size;
    mytype arr[CAPACITY];

public:
    Stack(){ size = 0; }
    void push(mytype item){
        if (size == CAPACITY)
            throw out_of_range("The stack is full");
        arr[size] = item;
        size++;
    }
    bool is_empty(){
        return size == 0;
    }
    void pop(){
        if (is_empty())
            throw out_of_range("The stack is already empty");
        size--;
    }
    int top(){
        if (is_empty())
            throw out_of_range("The stack is empty");
        return arr[size - 1];
    }
    void display(ostream& out){
        for (int i = 0; i < size; i++)
            out << arr[i] << " ";
    }
};
ostream& operator<<(ostream& out, Stack& stack){
    stack.display(out);
    out << endl;
    return out;
}
int main() {
    Stack stack;

    stack.push(1);
    stack.push(1245);
    stack.push(32564);
    stack.push(3756);
    stack.push(12453);
    stack.push(67);

    cout << stack;

    stack.pop();
    stack.pop();
    stack.pop();

    cout << stack;
    cout << stack.top();
}
