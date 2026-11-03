#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;
typedef int mytype;
const int CAPACITY = 100;
class myStatList {
  int size;
  mytype myList[CAPACITY];

public:
  myStatList();
  bool is_empty();
  void push_back(mytype val);
  void insertAt(int index, mytype val);
  void pop_back();
  void deleteAt(int index);
  void display(ostream &out);
  int search(mytype val);
};
