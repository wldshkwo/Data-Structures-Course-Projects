#include <iostream>
#include <fstream>
#include "hashTable.h"
#include <string>
#include <time.h>
#include <ctime>

using namespace std;

int main(int argc, char* argv[]){
    
    // implement this missing part
    // make the array size inside the hash table is 10007
    // read the input file given in argv[1] row by row
    // i: insert, u: update, d: delete, r: retrieval
    // print the number of valid insertion, update, deletion, retrieval,
    // the number of items in the table, and the elapsed time
    
    clock_t start, end;
    double duration;

    start = clock();
    
    int valIns = 0, valUpd = 0, valDel = 0, valRet = 0;
    HashTable<string>* table = new HashTable<string>(10007);
    
    if(argc >= 2) {
        ifstream input;
        input.open(argv[1]);
        string line;
        string op;
        string temp_SKU;
        string temp_name;
        while(!input.eof()){
            input >> op;
            if(op == "i") {
                input >> temp_SKU;
                getline(input, temp_name);
                if(table->insert(temp_SKU, temp_name)) {
                    valIns++;
                }
            }
            else if(op == "u") {
                input >> temp_SKU;
                getline(input, temp_name);
                if (table->update(temp_SKU, temp_name)) {
                    valUpd++;
                }
            }
            else if(op == "d") {
                input >> temp_SKU;
                if(table->erase(temp_SKU)) {
                    valDel++;
                }
            }
            else if(op == "r") {
                input >> temp_SKU;
                if(table->find(temp_SKU)) {
                    valRet++;
                }
            }
        }
    }
    
    cout << "The Number of Valid Insertion: " << valIns << endl;
    cout << "The Number of Valid Update: " << valUpd << endl;
    cout << "The Number of Valid Deletion: " << valDel << endl;
    cout << "The Number of Valid Retrieval: " << valRet << endl;
    cout << "Item numbers in the list: " << table->getSize() << endl;
    
    end = clock();
    duration = ( end - start ) / (double) CLOCKS_PER_SEC;

    cout<<"Time elapsed: "<< duration <<'\n';
    
}
