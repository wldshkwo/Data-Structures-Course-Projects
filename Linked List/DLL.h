#include <string>
using namespace std;

struct Node{
    string sku;
    string name;
    Node* succ;
    Node* pred;
};

class DLL{
    private:
    Node* headPtr;
    int itemCount;
    
    public:
    DLL();
    DLL(DLL& n);
    virtual ~DLL();
    Node* getHeadPtr();
    int search(string sku) const;
    bool insert(string sku, string name, int & count);
    bool update(string sku, string name, int & count);
    bool remove(string sku, int & count);
    int size();
    void display();
};
