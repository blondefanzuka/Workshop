#include <iostream>
using namespace std;
class Node {
    int value;
    Node *next = nullptr;

public:
    Node(int value, Node *next) : value{value}, next{next} {}
    int getValue() { return value; }
    Node *getNext() { return next; }
    Node* createNode(int value){
        Node* newNode = new Node(value, nullptr);
        next = newNode;
        return newNode;
    }
    Node* insertAfter(int value){
        Node* newNode = new Node(value, next);
        this->next = newNode;
        return newNode;
    }
    void deleteNext(){
        if (next == nullptr)
            return;
        Node* temp = next;
        next = next->getNext();
        delete temp;
    }
};
void displayAll(Node* head){
    Node* temp = head;
    while(temp != nullptr){
        cout << temp->getValue() << " ";
        temp = temp->getNext();
    }
    cout << endl;
}
int main() {
    Node* head = new Node(10, nullptr); //head
    Node* n2 = head->createNode(20);
    Node* n3 = n2->createNode(30);
    Node* n4 = n3->createNode(40);
    displayAll(head);
    Node* temp = head;
    head = head->getNext();
    delete temp;
    displayAll(head);
    while (head != nullptr) {
        Node* temp = head;
        head = head->getNext();
        delete temp;
    }
}
