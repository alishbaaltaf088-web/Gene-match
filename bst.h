#include <string>
using namespace std;

int compareStr(const string& a, const string& b);

class Node
{
public:
    string data;
    Node* left;
    Node* right;
    Node(string value)
    {
        data = value;
        left = NULL;
        right = NULL;
    }
};

class BST
{
    Node* root;
    int nodeCount;
    BST(const BST&);
    BST& operator=(const BST&);
    void inorderHelper(Node* current);
    void inorderToArrayHelper(Node* current, string arr[], int& index);
    int countNodesHelper(Node* current);
    int heightHelper(Node* current);
    void destroyHelper(Node* current);
    Node* removeHelper(Node* current, string value, bool& removed);
    void findCommonHelper(Node* current, BST& other, string result[], int& count);
    void findNonCommonHelper(Node* current, BST& other, string result[], int& count);
public:
    BST();
    ~BST();
    void insert(string value);
    bool search(string value);
    void inorder();
    void inorderToArray(string arr[], int& index);
    int countNodes();
    int height();
    int size();
    bool remove(string value);
    int findCommon(BST& other, string result[]);
    int findNonCommon(BST& other, string result[]);
    bool isEmpty();
};