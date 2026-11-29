#include <iostream>
#include <cstdio>
#include <ctime>
#include <fstream>
#include "DLL.h"
using namespace std;

int main(int argc, char* argv[]) {
    clock_t start, end;
    double duration;

    start = clock();

    /* Your code is here */
    int valIns = 0, valUpd = 0, valDel = 0, valRet = 0;
    
    DLL* list = new DLL();
    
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
                list->insert(temp_SKU, temp_name, valIns);
            }
            else if(op == "u") {
                input >> temp_SKU;
                getline(input, temp_name);
                list->update(temp_SKU, temp_name, valUpd);
            }
            else if(op == "d") {
                input >> temp_SKU;
                list->remove(temp_SKU, valDel);
            }
            else if(op == "r") {
                input >> temp_SKU;
                if(list->search(temp_SKU) != -1) {
                    valRet++;
                }
            }
        }
    }
    
    cout << "The Number of Valid Insertion: " << valIns << endl;
    cout << "The Number of Valid Update: " << valUpd << endl;
    cout << "The Number of Valid Deletion: " << valDel << endl;
    cout << "The Number of Valid Retrieval: " << valRet << endl;
    cout << "Item numbers in the list: " << list->size() << endl;

    end = clock();
    duration = ( end - start ) / (double) CLOCKS_PER_SEC;

    cout<<"elapsed time: "<< duration <<'\n';
}

