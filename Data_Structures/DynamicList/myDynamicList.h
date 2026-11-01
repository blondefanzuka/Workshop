#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;
typedef int mytype;
class MyDynList {
  int size;
  int capacity;
  mytype *myList;

public:
  MyDynList(int = 100);
  ~MyDynList();
  MyDynList &operator=(MyDynList &other);
  MyDynList(MyDynList &other);
  bool is_empty();
  void shrink_to_fit();
  void resize();
  void push_back(mytype val);
  void insertAt(int index, mytype val);
  void pop_back();
  void deleteAt(int index);
  int search(mytype val);
  void display(ostream &out);
  int getSize();
  int getCapacity();
  mytype &operator[](int index);
};

ostream &operator<<(ostream &out, MyDynList &myList);
