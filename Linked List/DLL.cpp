#include "DLL.h"
#include <iostream>
#include <string>
using namespace std;

// default constructor is already implemented
// do not modify the default constructor
DLL::DLL(){
    headPtr = nullptr;
    itemCount=0;
}

// return the head pointer of the list
// it is already implemented, do not modify it
Node* DLL::getHeadPtr(){
    return headPtr;
}

// copy construct, which copies an existing list n
// the new list is a different object from n
// the new list and object n have the same contents
// Please implement it
DLL::DLL(DLL& n){
    headPtr = nullptr;
    itemCount = 0;
    int i = 0;
    Node* currNode = n.headPtr;
    while(currNode != nullptr) {
        insert(currNode->sku, currNode->name, i);
        currNode = currNode->succ;
    }
}

// destructor
// release every node of the list
// Please implement it
DLL::~DLL(){
    Node* currNode = headPtr;
    while(currNode != NULL) {
        Node* nextNode = currNode->succ;
        delete currNode;
        currNode = nextNode;
    }
    headPtr = NULL;
    itemCount = 0;
}

// if some node has SKU matches string sku
// return the index value of the node
// the index value of the first node is 0, the second node is 1, etc.
// if there is no node matching sku, return -1
int DLL::search(string sku)const{
    int index = 0;
    bool found = false;
    Node* currNode = headPtr;
    if(currNode != NULL) {
        do {
            if(currNode->sku == sku) {
                found = true;
                break;
            }
            index++;
            currNode = currNode->succ;
        } while(currNode != NULL);
        if(found == true) {
            return index;
        }
    }
    return -1;
}


// insert (sku, name) to the existing list
// the SKU values of each node are organized in INCREASING order
// if there is a node matching sku value, return false; otherwise true
// else create a node with (sku, name), insert the node to the proper position
// parameter count is the counter of number of valid insertion
// remember to keep itemCount correct
// when you implement this method, consider the following situations:
// 1. list is empty
// 2. node should be inserted to the beginning of the list
// 3. node should be inserted to the middle of the list
// 4. node should be inserted to the end of the list
bool DLL::insert(string sku, string name, int & count){
    if(search(sku) != -1) {
        return false;
    }
    else {
        Node* newNode = new Node;
        newNode->sku = sku;
        newNode->name = name;
        if(headPtr == NULL) { //empty list
            newNode->succ = NULL;
            newNode->pred = NULL;
            headPtr = newNode;
        }
        else if(newNode->sku < headPtr->sku) { // smaller than the first element
            headPtr->pred = newNode;
            newNode->pred = NULL;
            newNode->succ = headPtr;
            headPtr = newNode;
        }
        else {
            Node* currNode = headPtr;
            while(currNode->succ != NULL && newNode->sku > currNode->succ->sku) {
                currNode = currNode->succ;
            }
            Node* currNext = currNode->succ;
            if(currNext != NULL) {
                currNext->pred = newNode;
            }
            currNode->succ = newNode;
            newNode->pred = currNode;
            newNode->succ = currNext;
        }
        count++;
        itemCount++;
        return true;
    }
}


// update the product name of the node containing sku value
// if there is no node containing sku, return false; otherwise replace the
// name of that node with the new name and return true
// parameter count is the counter of number of valid update
// the number of nodes does not change
bool DLL::update(string sku, string name, int & count){
    if(search(sku) == -1) {
        return false;
    }
    else {
        Node* currNode = headPtr;
        if(currNode != NULL) {
            do {
                if(currNode->sku == sku) {
                    break;
                }
                currNode = currNode->succ;
            } while(currNode != NULL);
            currNode->name = name;
            count++;
            return true;
        }
    }
    return false;
}


// remove node containing sku value
// if there is no node containing sku, return false; otherwise true
// parameter count is the counter of number of valid deletion
// remember to keep itemCount correct
// consider the following situations:
// 1. list is empty
// 2. node containing sku value is the first node
// 3. node containing sku value is in the middle of the list
// 4. node containing sku value is the last node of the list
bool DLL::remove(string sku, int & count){
    int searchIndex = search(sku);
    if(searchIndex == -1) {
        return false;
    }
    else {
        Node* currNode = headPtr;
        for(int i = 0; i <= searchIndex-1; i++) {
            if(currNode->succ != NULL) {
                currNode = currNode->succ;
            }
        }
        Node* currNext = currNode->succ;
        Node* currPrev = currNode->pred;
        if(currNext != NULL && currPrev != NULL) { // in the middle
            currPrev->succ = currNext;
            currNext->pred = currPrev;
            delete currNode;
            currNode = NULL;
        }
        else if(currPrev == NULL) { // first element, pred is nul
            if(currNext != NULL) {
                currNext->pred = NULL;
            }
            headPtr = currNext;
            delete currNode;
            currNode = NULL;
        }
        else if(currNext == NULL){ // last element, succ is null
            currPrev->succ = currNext;
            delete currNode;
            currNode = NULL;
        }
        itemCount--;
        count++;
    }
    return true;
}

// return the number of the nodes
// it is already implemented, do not modify it
int DLL::size(){
    return itemCount;
}

// iterate through each node
// print out SKU and memory address of each node
// do not modify this method
void DLL::display(){
    Node* temp;
    temp = headPtr;
    while (temp!= nullptr) {
        cout << temp->sku << "\t" << temp << endl;
        temp = temp->succ;
    }
}
