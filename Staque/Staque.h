#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

class Staque {
private:
    // Each node stores a value and has links to its two neighboring nodes
    struct Node {
        int value;
        Node* next;
        Node* previous;
    };

    // I keep track of both ends and the number of nodes in the Staque
    Node* front;
    Node* back;
    int size;
    // Because we have three separate remove functions 
    // i made a helper function to avoid reusing the same code
    int removeNode(Node* temp); 

public:
    Staque(); // Default constructor 
    Staque(const Staque& other); // Copy constructor
    ~Staque(); // Destructor

    void insert(int value); // Inserts even values at the front and odd to the back

    int remove(); // Removes the last element
    int remove(bool removeEven); // Removes an even or odd element from its end
    int remove(int numberOfEven, int numberOfOdd); // Removes the requested amount of even AND odd values
    bool removeValue(int value); // Removes the first occurrence of a value

    bool empty() const; // Checks if the staque is empty
    int getSize() const; // Returns the number of elements in the Staque
    int count(int value) const; // Counts how many times a value appears in the Staque

    void clear(); // Removes all elements from the Staque
    bool contains(int value) const; // Checks if a value exists in the staque
    void reverse(); // Reverses the order of the elements in the Staque
    void display() const; // Prints the Staque

    void display(ostream& out) const; // Allows the same display code to be used by the operator <<

    bool operator==(const Staque& other) const; // Checks if two Staques have the same elements
    Staque& operator=(const Staque& other); // Copies another Staque into this one

    bool validateIntegrity() const; // Checks if the pointers and size are correct

    // Move operations transfer the nodes instead of copying them
    Staque(Staque&& other); // Takes the nodes from another staque
    Staque& operator=(Staque&& other); // Replaces existing nodes with the other Staque's nodes
    
};

// Overloaded output operator
ostream& operator<<(ostream& out, const Staque& s);