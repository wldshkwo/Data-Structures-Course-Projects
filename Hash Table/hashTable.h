#include <iostream>
#include "SLL.h"
using  namespace  std;

template <class V>
class HashTable {
    int tableSize; // table size
    
    SLL<V>* table;
    
    // hash function, which maps a SKU to a slot of the table
    // convert the SKU to an integer k, then return k mod tableSize
    int hashFunction(V key){
        return stoi(key, 0, 10)  % tableSize;
    }
    
    public:
    // default constructor, which uses default table size 3
    HashTable(){
        tableSize = 3;
        table = new SLL<V>[tableSize];
    }
    
    // constructor, which use size as the table size
    HashTable(int size){
        tableSize = size;
        table = new SLL<V>[tableSize];
    }
    
    // search the SKU item in the table
    // if found, return true; otherwise, return false
    bool find(V item){
        if (table[hashFunction(item)].search(item) != nullptr) {
            return true;
        }
        else {
            return false;
        }
    }
    
    // insert (item1, item2) to the table
    // item1 is the SKU, item2 is the product name
    // use item1 as the key
    // if inserted, return true
    // otherwise (duplicate SKU), return false
    bool insert(V item1, V item2){
        if(table[hashFunction(item1)].search(item1) != nullptr) {
            return false;
        }
        else {
            table[hashFunction(item1)].insert(item1, item2);
            return true;
        }
    }
    
    // replace the product name of the item whose key value is item1 with item2
    // if updated, return true
    // otherwise (no such SKU), return false
    bool update(V item1, V item2){
        Node<V>* currNode = table[hashFunction(item1)].search(item1);
        if(currNode == nullptr) {
            return false;
        }
        else {
            currNode->name = item2;
            return true;
        }
    }
    
    // delete the item whose key value is item
    // if deleted, return true
    // otherwise, return false 
    bool erase(V item){
        return table[hashFunction(item)].remove(item);
    }

    // return the total number of nodes in the hash table    
    int getSize(){
      // implement this method
        int size = 0;
        for(int i = 0; i < tableSize; i++) {
            size += table[i].getSize();
        }
        return size;
    }

};
