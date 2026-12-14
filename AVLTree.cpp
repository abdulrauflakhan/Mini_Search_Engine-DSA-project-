
#include <iostream>
#include "AVLTree.h"

using namespace std;

// Node constructor
Node::Node(int value) {
    id = value;
    height = 1;
    left = NULL;
    right = NULL;
}

// AVL Tree constructor
AVLTree::AVLTree() {
    root = NULL;
}

// Calculate height
int AVLTree::getHeight(Node* node) {
    if (node == NULL)
        return 0;

    return node->height;
}

// Calculate balance factor
int AVLTree::getBalance(Node* node) {
    if (node == NULL)
        return 0;

    return getHeight(node->left) -
           getHeight(node->right);
}

// Find maximum
int AVLTree::max(int a, int b) {
    return (a > b) ? a : b;
}

// Right rotation (LL Case)
Node* AVLTree::rightRotate(Node* y) {
    Node* x = y->left;
    Node* temp = x->right;

    x->right = y;
    y->left = temp;

    y->height = 1 + max(
        getHeight(y->left),
        getHeight(y->right)
    );

    x->height = 1 + max(
        getHeight(x->left),
        getHeight(x->right)
    );

    return x;
}

// Left rotation (RR Case)
Node* AVLTree::leftRotate(Node* x) {
    Node* y = x->right;
    Node* temp = y->left;

    y->left = x;
    x->right = temp;

    x->height = 1 + max(
        getHeight(x->left),
        getHeight(x->right)
    );

    y->height = 1 + max(
        getHeight(y->left),
        getHeight(y->right)
    );

    return y;
}

// Insert node
Node* AVLTree::insertNode(Node* node, int id) {

    if (node == NULL)
        return new Node(id);

    if (id < node->id)
        node->left = insertNode(node->left, id);

    else if (id > node->id)
        node->right = insertNode(node->right, id);

    else
        return node;

    // Update height
    node->height = 1 + max(
        getHeight(node->left),
        getHeight(node->right)
    );

    // Calculate balance factor
    int balance = getBalance(node);

    // LL Case
    if (balance > 1 && id < node->left->id)
        return rightRotate(node);

    // RR Case
    if (balance < -1 && id > node->right->id)
        return leftRotate(node);

    // LR Case
    if (balance > 1 && id > node->left->id) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // RL Case
    if (balance < -1 && id < node->right->id) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// Public insertion function
void AVLTree::insert(int id) {
    root = insertNode(root, id);
}

// Inorder traversal
void AVLTree::inorder(Node* node) {
    if (node == NULL)
        return;

    inorder(node->left);

    cout << node->id << " ";

    inorder(node->right);
}

// Display tree
void AVLTree::display() {
    cout << "Document IDs: ";
    inorder(root);
    cout << endl;
}
