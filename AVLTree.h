
#ifndef AVLTREE_H
#define AVLTREE_H

struct Node {
    int id;
    int height;
    Node* left;
    Node* right;

    Node(int value);
};

class AVLTree {
private:
    Node* root;

    int getHeight(Node* node);
    int getBalance(Node* node);
    int max(int a, int b);

    Node* rightRotate(Node* y);
    Node* leftRotate(Node* x);

    Node* insertNode(Node* node, int id);

    void inorder(Node* node);

public:
    AVLTree();

    void insert(int id);
    void display();
};

#endif
