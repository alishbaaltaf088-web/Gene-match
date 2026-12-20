#include "bst.h"
#include <iostream>
using namespace std;

int compareStr(const string& a, const string& b)
{
    size_t i = 0;
    while (i < a.length() && i < b.length())
    {
        if (a[i] < b[i])
            return -1;
        if (a[i] > b[i])
            return 1;
        i++;
    }
    if (a.length() < b.length())
        return -1;
    if (a.length() > b.length())
        return 1;
    return 0;
}

BST::BST()
{
    root = NULL;
    nodeCount = 0;
}

BST::~BST()
{
    destroyHelper(root);
    root = NULL;
    nodeCount = 0;
}

void BST::destroyHelper(Node* current)
{
    if (current != NULL)
    {
        destroyHelper(current->left);
        destroyHelper(current->right);
        delete current;
    }
}

void BST::insert(string value)
{
    if (root == NULL)
    {
        root = new Node(value);
        nodeCount++;
        return;
    }
    Node* nodePtr = root;
    while (nodePtr != NULL)
    {
        int cmp = compareStr(value, nodePtr->data);
        if (cmp < 0)
        {
            if (nodePtr->left != NULL)
                nodePtr = nodePtr->left;
            else
            {
                nodePtr->left = new Node(value);
                nodeCount++;
                return;
            }
        }
        else if (cmp > 0)
        {
            if (nodePtr->right != NULL)
                nodePtr = nodePtr->right;
            else
            {
                nodePtr->right = new Node(value);
                nodeCount++;
                return;
            }
        }
        else
            return;
    }
}

bool BST::search(string value)
{
    Node* nodePtr = root;
    while (nodePtr != NULL)
    {
        int cmp = compareStr(value, nodePtr->data);
        if (cmp == 0)
            return true;
        else if (cmp < 0)
            nodePtr = nodePtr->left;
        else
            nodePtr = nodePtr->right;
    }
    return false;
}

void BST::inorderHelper(Node* current)
{
    if (current != NULL)
    {
        inorderHelper(current->left);
        cout << current->data << endl;
        inorderHelper(current->right);
    }
}

void BST::inorderToArrayHelper(Node* current, string arr[], int& index)
{
    if (current != NULL)
    {
        inorderToArrayHelper(current->left, arr, index);
        arr[index] = current->data;
        index++;
        inorderToArrayHelper(current->right, arr, index);
    }
}

int BST::countNodesHelper(Node* current)
{
    if (current == NULL)
        return 0;
    return 1 + countNodesHelper(current->left) + countNodesHelper(current->right);
}

int BST::heightHelper(Node* current)
{
    if (current == NULL)
        return 0;
    int leftHeight = heightHelper(current->left);
    int rightHeight = heightHelper(current->right);
    if (leftHeight > rightHeight)
        return 1 + leftHeight;
    return 1 + rightHeight;
}

void BST::findCommonHelper(Node* current, BST& other, string result[], int& count)
{
    if (current != NULL)
    {
        findCommonHelper(current->left, other, result, count);
        if (other.search(current->data))
        {
            result[count] = current->data;
            count++;
        }
        findCommonHelper(current->right, other, result, count);
    }
}

void BST::findNonCommonHelper(Node* current, BST& other, string result[], int& count)
{
    if (current != NULL)
    {
        findNonCommonHelper(current->left, other, result, count);
        if (!other.search(current->data))
        {
            result[count] = current->data;
            count++;
        }
        findNonCommonHelper(current->right, other, result, count);
    }
}

Node* BST::removeHelper(Node* current, string value, bool& removed)
{
    if (current == NULL)
        return NULL;
    int cmp = compareStr(value, current->data);
    if (cmp < 0)
        current->left = removeHelper(current->left, value, removed);
    else if (cmp > 0)
        current->right = removeHelper(current->right, value, removed);
    else
    {
        removed = true;
        if (current->left == NULL)
        {
            Node* rightChild = current->right;
            delete current;
            return rightChild;
        }
        if (current->right == NULL)
        {
            Node* leftChild = current->left;
            delete current;
            return leftChild;
        }
        Node* successor = current->right;
        while (successor->left != NULL)
            successor = successor->left;
        current->data = successor->data;
        current->right = removeHelper(current->right, successor->data, removed);
    }
    return current;
}

void BST::inorder() { inorderHelper(root); }
void BST::inorderToArray(string arr[], int& i) { inorderToArrayHelper(root, arr, i); }
int  BST::countNodes() { return countNodesHelper(root); }
int  BST::height() { return heightHelper(root); }
int  BST::size() { return nodeCount; }
bool BST::isEmpty() { return root == NULL; }

int BST::findCommon(BST& other, string result[])
{
    int count = 0;
    findCommonHelper(root, other, result, count);
    return count;
}

int BST::findNonCommon(BST& other, string result[])
{
    int count = 0;
    findNonCommonHelper(root, other, result, count);
    return count;
}

bool BST::remove(string value)
{
    bool removed = false;
    root = removeHelper(root, value, removed);
    if (removed)
        nodeCount--;
    return removed;
}