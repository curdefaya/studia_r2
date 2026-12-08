#include<iostream>
#include<algorithm>
using namespace std;


    struct node {
        int data;
        node* left;
        node* right;
    };

    void insert(int x, node*& t)
    {
        if(t == NULL)
        {
            t = new node;
            t->data = x;
            t->left = t->right = NULL;
        }
        else if(x < t->data)
            insert(x, t->left);
        else if(x > t->data)
            insert(x, t->right);
    }

    node* findMin(node* t)
    {
        if(t == NULL)
            return NULL;
        else if(t->left == NULL)
            return t;
        else
            return findMin(t->left);
    }

    node* findMax(node* t) {
        if(t == NULL)
            return NULL;
        else if(t->right == NULL)
            return t;
        else
            return findMax(t->right);
    }

    // node* remove(int x, node* t) {
    //     node* temp;
    //     if(t == NULL)
    //         return NULL;
    //     else if(x < t->data)
    //         t->left = remove(x, t->left);
    //     else if(x > t->data)
    //         t->right = remove(x, t->right);
    //     else if(t->left && t->right)
    //     {
    //         temp = findMin(t->right);
    //         t->data = temp->data;
    //         t->right = remove(t->data, t->right);
    //     }
    //     else
    //     {
    //         temp = t;
    //         if(t->left == NULL)
    //             t = t->right;
    //         else if(t->right == NULL)
    //             t = t->left;
    //         delete temp;
    //     }

    //     return t;
    // }

    void inorder(node* t) {
        if(t == NULL)
            return;
        inorder(t->left);
        cout << t->data << " ";
        inorder(t->right);
    }

    node* find(node* t, int x) {
        if(t == NULL)
            return NULL;
        else if(x < t->data)
            return find(t->left, x);
        else if(x > t->data)
            return find(t->right, x);
        else
            return t;
    }

    bool containts(node* t, int x) {
        if(t == NULL){
            return 0;
        }
        else if(x < t->data)
            return containts(t->left, x);
        else if(x > t->data)
            return containts(t->right, x);
        else
            return 1;
    }


    int height(node* t) {
        if (t == nullptr) 
            return 0; 
        return 1 + max(height(t->left), height(t->right));
    }


int main() {
    node* root = nullptr;
    int tab[] = {8 ,3, 12, 1, 6, 10, 15, 4, 7};
    for(int i =0; i<sizeof(tab)/sizeof(tab[0]); i++){
        insert(tab[i], root);
    }
    inorder(root);
    cout << "\n";
    cout << containts(root, 3) << "\n";
    cout << containts(root, 6) << "\n";
    cout << containts(root, 100) << "\n";
    cout << "\n";
    cout << height(root);
    return 0; 
}