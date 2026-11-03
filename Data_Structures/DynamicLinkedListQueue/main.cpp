#include<iostream>
using namespace std;
class LinkedQueue{
    class Node{
    public:
        int value;
        Node* next;
        Node(int value) : value{value}, next{nullptr} {}
    };
    int size;
    Node* top;
    Node* tail;
public:
    LinkedQueue(){
        size = 0; 
        top = tail = nullptr;
    }
    LinkedQueue(LinkedQueue& other){
            top = tail = nullptr;
            size = other.size;
        if (!other.isEmpty()){
            top = tail = new Node(other.top->value);
            Node* otherTop = other.top->next;
            for (int i = 0; i < size - 1; i++) {
                Node* newNode = new Node(otherTop->value);
                tail->next = newNode;
                tail = tail->next;
                otherTop = otherTop->next;
            }
        }
    }
    LinkedQueue& operator=(LinkedQueue& other) {
        if (this != &other) {
    
            while (!isEmpty())
                pop_top();
    
            top = tail = nullptr;
            size = other.size;
    
            if (!other.isEmpty()) {
                top = tail = new Node(other.top->value);
                Node* otherTop = other.top->next;
    
                for (int i = 0; i < size - 1; i++) {
                    Node* newNode = new Node(otherTop->value);
                    tail->next = newNode;
                    tail = tail->next;
                    otherTop = otherTop->next;
                }
            }
        }
    
        return *this;
    }
    bool isEmpty(){
        return size == 0;
    }
    void push_back(int val){
        if (isEmpty())
            top = tail = new Node(val);
        else {
            tail->next = new Node(val);
            tail = tail->next;
        }
        size++;
    }
    void pop_top(){
        if (!isEmpty()){
            if (top == tail)
                tail = nullptr;
            Node* topTemp = top->next;
            delete top;
            top = topTemp;
            size--;
        }
    }
    ~LinkedQueue(){
        while(!isEmpty())
            pop_top();
    }
    void display(ostream& out){
        Node* tempTop = top;
        for (int i = 0; i < size; i++){
            out << tempTop->value << " ";
            tempTop = tempTop->next;
        }
        out << endl;
    }
};
ostream & operator<<(ostream & out, LinkedQueue & q){
    q.display(out);
    return out;
}
int main()
{
    LinkedQueue q;
      q.push_back(10);
      q.push_back(1);
      q.push_back(15);
      q.push_back(25);
      cout<< q << endl;
      q.pop_top();
      cout << q << endl;
  
      LinkedQueue q2 = q;
      q2.push_back(55);
      q2.push_back(75);
      cout << q2 << endl;
      cout << q << endl; 
}