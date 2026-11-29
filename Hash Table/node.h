#include <iostream>
using  namespace  std;

template <class T>
struct  Node{
  T SKU;
  T name;
  Node<T>*  next;
};

