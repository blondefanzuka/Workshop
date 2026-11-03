#include<iostream>
#include <stdexcept>
using namespace std;
typedef int mytype;
class MyStack{
    class Node{
    public:
        mytype value;
        Node* next;
        Node(mytype value, Node* next = nullptr);
    };
    Node* top;
    int size;
public:
    MyStack();
    ~MyStack();
    bool is_empty() const;
    MyStack(const MyStack& other);
    void push(mytype item);
    void pop();
    mytype topValue();
    MyStack& operator=(const MyStack& other);
    mytype& operator[](int index);
    void display(ostream& out);
};
