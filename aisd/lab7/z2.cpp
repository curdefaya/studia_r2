#include <iostream>
#include <algorithm>
#include <climits> 

using namespace std;

struct node {
    int data;
    node* left;
    node* right;
};

void insert(int x, node*& t) {
    if (t == nullptr) {
        t = new node;
        t->data = x;
        t->left = t->right = nullptr;
    }
    else if (x < t->data)
        insert(x, t->left);
    else if (x > t->data)
        insert(x, t->right);
}

node* findMin(node* t) {
    if (t == nullptr)
        return nullptr;
    else if (t->left == nullptr)
        return t;
    else
        return findMin(t->left);
}

node* remove(node* root, int value) {
    if (root == nullptr)
        return nullptr;

    if (value < root->data) {
        root->left = remove(root->left, value);
    }
    else if (value > root->data) {
        root->right = remove(root->right, value);
    }
    else {
        if (root->left != nullptr && root->right != nullptr) {
            node* temp = findMin(root->right); 
            root->data = temp->data;
            root->right = remove(root->right, temp->data);
        }
        else {
            node* temp = root;
            if (root->left == nullptr)
                root = root->right;
            else if (root->right == nullptr)
                root = root->left;
            delete temp;
        }
    }
    return root;
}

bool isBSTHelper(node* t, int minValue, int maxValue) {
    if (t == nullptr)
        return true;

    if (t->data <= minValue || t->data >= maxValue)
        return false;

    return isBSTHelper(t->left, minValue, t->data) &&
           isBSTHelper(t->right, t->data, maxValue);
}

bool isBST(node* root) {
    return isBSTHelper(root, INT_MIN, INT_MAX);
}

int height(node* t) {
    if (t == nullptr)
        return 0;
    return 1 + max(height(t->left), height(t->right));
}

node* findWithCount(node* t, int x, int& comparisons) {
    if (t == nullptr)
        return nullptr;

    comparisons++; 
    if (x == t->data)
        return t;

    comparisons++; 
    if (x < t->data)
        return findWithCount(t->left, x, comparisons);
    else
        return findWithCount(t->right, x, comparisons);
}

void inorder(node* t) {
    if (t == nullptr)
        return;
    inorder(t->left);
    cout << t->data << " ";
    inorder(t->right);
}

void clear(node*& t) {
    if (t == nullptr) return;
    clear(t->left);
    clear(t->right);
    delete t;
    t = nullptr;
}

int main() {
    node* root = nullptr;
    int tab[] = {8, 3, 12, 1, 6, 10, 15, 4, 7};
    for (int x : tab) insert(x, root);

    cout << "poczatkowe: ";
    inorder(root);
    cout << "\npoprawne " << (isBST(root) ? "TAK" : "NIE") << endl;

    root = remove(root, 1);  
    root = remove(root, 12); 
    root = remove(root, 3);  

    cout << "usun 1, 12, 3: ";
    inorder(root);
    cout << "\npoprawne " << (isBST(root) ? "TAK" : "NIE") << endl;

    node* badRoot = new node{10, nullptr, nullptr};
    badRoot->left = new node{5, nullptr, nullptr};
    badRoot->right = new node{15, new node{6, nullptr, nullptr}, nullptr};
    cout << "poprawne " << (isBST(badRoot) ? "TAK" : "NIE") << "\n\n";

    node* treeA = nullptr;
    node* treeB = nullptr;

    int dataA[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int dataB[] = {6, 3, 8, 2, 4, 7, 9, 1, 5, 10};

    for (int x : dataA) insert(x, treeA);
    for (int x : dataB) insert(x, treeB);

    int compA = 0, compB = 0;
    findWithCount(treeA, 10, compA);
    findWithCount(treeB, 10, compB);

    cout << "A posortowane wysokosc: " << height(treeA) 
         << "; porownania przy 10: " << compA << endl;
    cout << "B zrownowazone wysokosc: " << height(treeB) 
         << "; porownania przy 10: " << compB << endl;

    clear(root);
    clear(badRoot);
    clear(treeA);
    clear(treeB);

    return 0;
}
