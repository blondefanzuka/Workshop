#include "MyStack.h"
#include <stdexcept>
MyStack::Node::Node(mytype value, Node* next) : value{value}, next{next} {}
MyStack::MyStack(){
    size = 0;
    top = nullptr;
}
MyStack::~MyStack(){
    while (!is_empty())
        pop();
}
bool MyStack::is_empty() const{
    return size == 0;
}
MyStack::MyStack(const MyStack& other){
    this->size = other.size;
    this->top = nullptr;
    if(!other.is_empty()){
        this->top = new Node(other.top->value);
        Node* thisit = this->top;
        Node* otherit = other.top->next;
        while(otherit != nullptr){
            thisit->next = new Node(otherit->value);
            thisit = thisit->next;
            otherit = otherit->next;
        }
    } 
}
void MyStack::push(mytype item){
    top = new Node(item, top);
    size++;
}
void MyStack::pop(){
    if (is_empty())
        throw out_of_range("The stack is already empty");
    Node* temp = top;
    top = top->next;
    delete temp;
    size--;
}
mytype MyStack::topValue(){
    if (is_empty())
        throw out_of_range("The stack is empty");
    return top->value;
}
MyStack& MyStack::operator=(const MyStack &other){
    if (this != &other){
        while(!this->is_empty())
            pop();
        if (!other.is_empty()){
            this->top = new Node(other.top->value);
            Node* thisit = this->top;
            Node* otherit = other.top->next; 
            while(otherit != nullptr){
                thisit->next = new Node(otherit->value);
                thisit = thisit->next;
                otherit = otherit->next;
            }
        }
        this->size = other.size;
    }
    return *this;
}
mytype& MyStack::operator[](int index){
    if (index < 0 || index >= size)
        throw out_of_range("Invalid index");
    Node* temp = this->top;
    for (int i = 0; i < index; i++)
        temp = temp->next;
    return temp->value;
}
void MyStack::display(ostream& out){
    Node* temp = this->top;
    for (int i = 0; i < size; i++){
        out << temp->value << " ";
        temp = temp->next;
    }
}