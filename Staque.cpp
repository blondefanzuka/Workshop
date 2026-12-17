#include "Staque.h"

Staque::Staque() {
    size = 0;
    front = back = nullptr;
}

Staque::Staque(const Staque &other) {
    size = 0;
    front = back = nullptr;
    // Build the copy in a temporary Staque so it can clean up if needed be
    Staque temp;
    Node *otherit = other.front;
    while (otherit != nullptr) {
        // Add directly to the back to keep the original order
        Node *newNode = new Node{otherit->value, nullptr, temp.back};
        if (temp.empty())
            temp.front = temp.back = newNode;
        else {
            temp.back->next = newNode;
            temp.back = newNode;
        }
        temp.size++;
        otherit = otherit->next;
    }
    front = temp.front;
    back = temp.back;
    size = temp.size;

    // The nodes now belong to this object not the temporary one
    temp.front = temp.back = nullptr;
    temp.size = 0;
}

// Take the existing nodes without creating new ones
Staque::Staque(Staque &&other) {
    front = other.front;
    back = other.back;
    size = other.size;
    // Leave the old object empty so it does not delete the moved nodes
    other.front = other.back = nullptr;
    other.size = 0;
}

Staque::~Staque() { clear(); }

Staque &Staque::operator=(const Staque &other) {
    if (this != &other) {
        // Make the new copy before deleting the old nodes
        Staque temp(other);

        clear();

        front = temp.front;
        back = temp.back;
        size = temp.size;

        // Leave the temporary staque empty so it does not delete these nodes
        temp.front = temp.back = nullptr;
        temp.size = 0;
    }
    return *this;
}

// Delete the current nodes before taking the other objects nodes
Staque &Staque::operator=(Staque &&other) {
    if (this != &other) {
        clear();

        front = other.front;
        back = other.back;
        size = other.size;

        other.front = other.back = nullptr;
        other.size = 0;
    }
    return *this;
}

void Staque::insert(int value) {
    Node *newNode = new Node{value, nullptr, nullptr};

    // The first node added is both the front and the back
    if (empty())
        front = back = newNode;
    // Even values go to the front and the odd values go to the back
    else if (value % 2 == 0) {
        newNode->next = front;
        front->previous = newNode;
        front = newNode;
    } else {
        newNode->previous = back;
        back->next = newNode;
        back = newNode;
    }
    size++;
}

int Staque::removeNode(Node *temp) {
    int value = temp->value;

    // Connect the previous node to the next one or update front
    if (temp->previous != nullptr)
        temp->previous->next = temp->next;
    else
        front = temp->next;

    // Do the same in the other direction or update back
    if (temp->next != nullptr)
        temp->next->previous = temp->previous;
    else
        back = temp->previous;

    // The node is no longer part of the staque
    delete temp;
    size--;
    return value; // since someof the removving functions need the removed value
}

int Staque::remove() {
    // if the staque is already empty we cant remove anything
    if (empty())
        throw out_of_range("The Staque is empty");

    // By default we remove from the back
    return removeNode(back);
}

int Staque::remove(bool removeEven) {
    // if the staque is already empty we cant remove anything
    if (empty())
        throw out_of_range("The Staque is empty");
    // We check the given bool's truthness
    if (removeEven) {
        if (front->value % 2 != 0)
            throw out_of_range("No even values at the front");

        return removeNode(front);
    } else {
        if (back->value % 2 == 0)
            throw out_of_range("No odd values at the back");

        return removeNode(back);
    }
}

int Staque::remove(int numberOfEven, int numberOfOdd) {
    if (numberOfEven < 0 || numberOfOdd < 0)
        throw invalid_argument("Invalid number of elements");
    Node *temp = front;
    // Check the even values
    for (int i = 0; i < numberOfEven; i++) {
        if (temp == nullptr || temp->value % 2 != 0)
            throw out_of_range("Not enough even values");
        temp = temp->next;
    }
    temp = back;
    // Check the odd values
    for (int i = 0; i < numberOfOdd; i++) {
        if (temp == nullptr || temp->value % 2 == 0)
            throw out_of_range("Not enough odd values");
        temp = temp->previous;
    }
    // Only startremoving once both amounts have been checked
    for (int i = 0; i < numberOfEven; i++)
        remove(true);
    for (int i = 0; i < numberOfOdd; i++)
        remove(false);
    return numberOfEven + numberOfOdd;
}

bool Staque::removeValue(int value) {
    Node *temp = front;
    while (temp != nullptr) {
        if (temp->value == value) {
            // Stop after removing the first match
            removeNode(temp);
            return true;
        }
        temp = temp->next;
    }
    return false;
}

// Keep removing nodes untill the Staque is empty
void Staque::clear() {
    while (front != nullptr)
        removeNode(front);
}

bool Staque::empty() const { return size == 0; }

int Staque::getSize() const { return size; }

bool Staque::contains(int value) const {
    Node *temp = front;
    while (temp != nullptr) {
        if (temp->value == value)
            return true;
        temp = temp->next;
    }
    return false;
}

int Staque::count(int value) const {
    int counter = 0;
    Node *temp = front;

    while (temp != nullptr) {
        if (temp->value == value)
            counter++;
        temp = temp->next;
    }
    return counter;
}

void Staque::reverse() {
    Node *temp = front;
    while (temp != nullptr) {
        // save the next node before swapping the linkage
        Node *nextNode = temp->next;
        temp->next = temp->previous;
        temp->previous = nextNode;
        temp = nextNode;
    }
    // The old fronnt has now become the back node
    temp = front;
    front = back;
    back = temp;
}

bool Staque::operator==(const Staque &other) const {
    if (size != other.size)
        return false;

    // compare values in the same order
    Node *thisit = front;
    Node *otherit = other.front;

    while (thisit != nullptr) {
        if (thisit->value != otherit->value)
            return false;

        thisit = thisit->next;
        otherit = otherit->next;
    }
    return true;
}

bool Staque::validateIntegrity() const {
    if (size < 0)
        return false;
    if (empty())
        return front == nullptr && back == nullptr;
    if (front == nullptr || back == nullptr)
        return false;
    // The outside noode links of the first and last nodes should be null
    if (front->previous != nullptr || back->next != nullptr)
        return false;
    Node *temp = front;
    // Check the links and count the nodes going forward
    Node *previousNode = nullptr;
    int counter = 0;
    while (temp != nullptr) {
        if (counter >= size || temp->previous != previousNode)
            return false;
        previousNode = temp;
        temp = temp->next;
        counter++;
    }
    if (counter != size || previousNode != back)
        return false;
    temp = back;
    // Repeat the check going backwards
    Node *nextNode = nullptr;
    counter = 0;
    while (temp != nullptr) {
        if (counter >= size || temp->next != nextNode)
            return false;

        nextNode = temp;
        temp = temp->previous;
        counter++;
    }

    return counter == size && nextNode == front;
}

void Staque::display(ostream &out) const {
    Node *temp = front;
    out << " (front) ";

    while (temp != nullptr) {
        out << temp->value << " ";
        temp = temp->next;
    }
    out << " (back) ";
}

void Staque::display() const {
    display(cout);
    cout << endl;
}

ostream &operator<<(ostream &out, const Staque &s) {
    s.display(out);
    return out;
}
