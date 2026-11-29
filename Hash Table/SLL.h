#include <iostream>
#include "node.h"
using  namespace  std;

template <class U>
class SLL {
    
    Node<U> * headPtr;
    int size;
    
    public:
    // default constructor
    SLL(){
        size = 0;
        headPtr = nullptr;
    }

    // destructor    
    ~SLL(){
        Node<U>* currNode = headPtr;
        while(currNode != nullptr) {
            Node<U>* nextNode = currNode->next;
            delete currNode;
            currNode = nextNode;
        }
        headPtr = nullptr;
        size = 0;
    }
    
    Node<U>* getHeadPtr(){
        return headPtr;
    }
    
    // insert (item1, item2) to the list
    // item1 is the SKU, item2 is the product name
    void insert(U item1, U item2){
        Node<U>* newNode = new Node<U>();
        newNode->SKU = item1;
        newNode->name = item2;
        newNode->next = nullptr;
        if(headPtr == nullptr) { // if the list is empty
            headPtr = newNode;
            size++;
        }
        else {
            Node<U>* currNode = headPtr;
            while(currNode->next != nullptr) { // else traverse the list until the last node
                currNode = currNode->next;
            }
            currNode->next = newNode; // new node is added to the end of the list
            size++;
        }
    }
    
    // if find the item1 value, return the pointer to the node
    // otherwise, return nullptr
    Node<U>* search(U item1){
        Node<U>* currNode = headPtr;
        while(currNode != nullptr) {
            if(currNode->SKU == item1) {
                return currNode;
            }
            currNode = currNode->next;
        }
        return nullptr;
    }
    
    // remove the node with key value: item1
    // if removed, return true
    // otherwise, return false
    bool remove(U item1){
        if(headPtr != nullptr) { // if the list isn't empty
            if(headPtr->SKU == item1 ) { // if the first element has the requested SKU
                Node<U>* tempHead = headPtr;
                headPtr = headPtr->next;
                delete tempHead;
                size--;
                return true;
            }
            else {
                Node<U>* currNode = headPtr;
                while(currNode->next != nullptr) { // traverse the node until the second last node
                    if(currNode->next->SKU == item1) {
                    // deletes currNode->next if the next node has the requested SKU
                    //currNode->next can't be NULL, only up to the last element
                        Node<U>* nextNext = currNode->next->next; // nextNext can be NULL
                        delete currNode->next; // deletes the node with the requested SKU
                        currNode->next = nextNext; // changes the next pointer of the node previous to the deleted
                        size--;
                        return true; // returns true only if the node is found
                    }
                    currNode = currNode->next;
                }
            }
        }
        return false; // returns false if the list is empty or the node isn't removed from the list
    }
    
    int getSize(){
        return size;
    }
    
    // display the SKU values of each node in the linked list
    void display(){
        Node<U>* temp;
        temp = headPtr;
        while (temp!= nullptr) {
            cout << temp->SKU << endl;
            temp = temp->next;
        }
    }
};


