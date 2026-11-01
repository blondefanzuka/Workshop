#include "myDynamicList.h"
#include <stdexcept>
#include <wchar.h>
MyDynList::MyDynList(int capacity) {
  if (capacity <= 0)
    throw invalid_argument("Capacity must be a positive number");
  this->capacity = capacity;
  size = 0;
  myList = new mytype[capacity];
}
MyDynList::~MyDynList() { delete[] myList; }
int MyDynList::getSize() { return size; }

int MyDynList::getCapacity() { return capacity; }
MyDynList& MyDynList::operator=(MyDynList &other) {
  if (this != &other) {
    if (this->capacity < other.capacity) {
      this->capacity = other.capacity;
      delete[] myList;
      this->myList = new mytype[this->capacity];
    }
    this->size = other.size;
    for (int i = 0; i < size; i++) {
      this->myList[i] = other.myList[i];
    }
  }
  return *this;
}
MyDynList::MyDynList(MyDynList &other) {
  this->capacity = other.capacity;
  this->size = other.size;
  myList = new mytype[other.capacity];
  for (int i = 0; i < size; i++) {
    this->myList[i] = other.myList[i];
  }
}
bool MyDynList::is_empty() { return size == 0; }
void MyDynList::shrink_to_fit() {
  if (capacity > size && !is_empty()) {
    capacity = size;
    mytype *tempList = new mytype[capacity];
    for (int i = 0; i < size; i++) {
      tempList[i] = myList[i];
    }
    delete[] myList;
    myList = tempList;
  }
}
void MyDynList::resize() {
  capacity *= 2;
  mytype *templist = new mytype[capacity];
  for (int i = 0; i < size; i++) {
    templist[i] = myList[i];
  }
  delete[] myList;
  myList = templist;
}
void MyDynList::push_back(mytype val) {
  if (capacity == size) {
    resize();
  }
  myList[size] = val;
  size++;
}
void MyDynList::insertAt(int index, mytype val) {
  if (index > size || index < 0) {
    throw out_of_range("The given index is not supported");
  }
  if (capacity == size) {
    resize();
  }
  for (int i = size; i > index; i--) {
    myList[i] = myList[i - 1];
  }
  myList[index] = val;
  size++;
}
void MyDynList::pop_back() {
  if (!is_empty()) {
    size--;
  }
}
void MyDynList::deleteAt(int index) {
  if (is_empty() || index >= size || index < 0)
    throw out_of_range("Invalid index, or the list is empty");
  for (int i = index; i < size - 1; i++) {
    myList[i] = myList[i + 1];
  }
  size--;
}
int MyDynList::search(mytype val) {
  for (int i = 0; i < size; i++) {
    if (myList[i] == val)
      return i;
  }
  return -1;
}
void MyDynList::display(ostream &out) {
  for (int i = 0; i < size; i++)
    out << myList[i] << " ";
}
mytype &MyDynList::operator[](int index) {
  if (index < 0 || index >= size)
    throw out_of_range("Invalid index");
  return myList[index];
}
ostream &operator<<(ostream &out, MyDynList &myList) {
  myList.display(out);
  return out;
}
