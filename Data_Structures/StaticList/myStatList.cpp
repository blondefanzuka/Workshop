#include "myStatList.h"

myStatList::myStatList() { size = 0; }
bool myStatList::is_empty() { return size == 0; }
void myStatList::push_back(mytype val) {
  if (size == CAPACITY)
    throw out_of_range("The list is full! Can not insert a value");
  myList[size] = val;
  size++;
}
void myStatList::insertAt(int index, mytype val) {
  if (index < 0 || index > size || size == CAPACITY)
    throw out_of_range("Index is not supported, or the list is full");
  for (int i = size; i > index; i--)
    myList[i] = myList[i - 1];
  myList[index] = val;
  size++;
}

void myStatList::pop_back() {
  if (is_empty())
    throw out_of_range("List is already empty");
  size--;
}

void myStatList::deleteAt(int index) {
  if (index < 0 || index >= size || is_empty())
    throw out_of_range("Index is not supported, or the list is full");
  for (int i = index; i < size - 1; i++)
    myList[i] = myList[i + 1];
  size--;
}
void myStatList::display(ostream &out) {
    for (int i = 0; i < size; i++)
        out << myList[i] << " ";
}
int myStatList::search(mytype val) {
  for (int i = 0; i < size; i++)
    if (val == myList[i])
      return i;
  return -1;
}
