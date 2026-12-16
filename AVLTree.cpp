#include <iostream>
#include <cstddef>
#include "AVLTree.h"
using namespace std;

AVLTree::AVLTree()
{
    root = NULL;
    count = 0;
}

AVLTree::~AVLTree()
{
    destroy(root);
}

int AVLTree::maxOf(int a, int b) const
{
    if (a > b)
        return a;
    return b;
}

int AVLTree::height(AVLNode* node) const
{
    if (node == NULL)
        return 0;
    return node->height;
}

int AVLTree::balanceFactor(AVLNode* node) const
{
    if (node == NULL)
        return 0;
    return height(node->left) - height(node->right);
}

void AVLTree::updateHeight(AVLNode* node)
{
    node->height = 1 + maxOf(height(node->left), height(node->right));
}

AVLNode* AVLTree::rotateLL(AVLNode* z)
{
    AVLNode* y = z->left;
    z->left = y->right;
    y->right = z;
    updateHeight(z);
    updateHeight(y);
    return y;
}

AVLNode* AVLTree::rotateRR(AVLNode* z)
{
    AVLNode* y = z->right;
    z->right = y->left;
    y->left = z;
    updateHeight(z);
    updateHeight(y);
    return y;
}

AVLNode* AVLTree::rotateLR(AVLNode* z)
{
    z->left = rotateRR(z->left);
    return rotateLL(z);
}

AVLNode* AVLTree::rotateRL(AVLNode* z)
{
    z->right = rotateLL(z->right);
    return rotateRR(z);
}

AVLNode* AVLTree::balance(AVLNode* node)
{
    updateHeight(node);
    int bf = balanceFactor(node);

    if (bf > 1)
    {
        if (balanceFactor(node->left) >= 0)
            return rotateLL(node);
        return rotateLR(node);
    }
    if (bf < -1)
    {
        if (balanceFactor(node->right) <= 0)
            return rotateRR(node);
        return rotateRL(node);
    }
    return node;
}

AVLNode* AVLTree::insertNode(AVLNode* node, int id, int slot, bool& inserted)
{
    if (node == NULL)
    {
        AVLNode* newNode = new AVLNode;
        newNode->id = id;
        newNode->slot = slot;
        newNode->height = 1;
        newNode->left = NULL;
        newNode->right = NULL;
        inserted = true;
        return newNode;
    }
    if (id < node->id)
        node->left = insertNode(node->left, id, slot, inserted);
    else if (id > node->id)
        node->right = insertNode(node->right, id, slot, inserted);
    else
        return node;
    return balance(node);
}

AVLNode* AVLTree::minNode(AVLNode* node) const
{
    while (node->left != NULL)
        node = node->left;
    return node;
}

AVLNode* AVLTree::deleteNode(AVLNode* node, int id, bool& deleted)
{
    if (node == NULL)
        return NULL;

    if (id < node->id)
        node->left = deleteNode(node->left, id, deleted);
    else if (id > node->id)
        node->right = deleteNode(node->right, id, deleted);
    else
    {
        deleted = true;
        if (node->left == NULL || node->right == NULL)
        {
            AVLNode* child = node->left;
            if (child == NULL)
                child = node->right;
            delete node;
            return child;
        }
        AVLNode* successor = minNode(node->right);
        node->id = successor->id;
        node->slot = successor->slot;
        bool ignore = false;
        node->right = deleteNode(node->right, successor->id, ignore);
    }
    return balance(node);
}

void AVLTree::collectInorder(AVLNode* node, int ids[], int slots[], int& position) const
{
    if (node == NULL)
        return;
    collectInorder(node->left, ids, slots, position);
    ids[position] = node->id;
    slots[position] = node->slot;
    position++;
    collectInorder(node->right, ids, slots, position);
}

void AVLTree::printSideways(AVLNode* node, int level) const
{
    if (node == NULL)
        return;
    printSideways(node->right, level + 1);
    for (int i = 0; i < level; i++)
        cout << "        ";
    cout << node->id << " (h=" << node->height << ", bf=" << balanceFactor(node) << ")" << endl;
    printSideways(node->left, level + 1);
}

void AVLTree::destroy(AVLNode* node)
{
    if (node == NULL)
        return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

bool AVLTree::insert(int id, int slot)
{
    bool inserted = false;
    root = insertNode(root, id, slot, inserted);
    if (inserted)
        count++;
    return inserted;
}

bool AVLTree::remove(int id)
{
    bool deleted = false;
    root = deleteNode(root, id, deleted);
    if (deleted)
        count--;
    return deleted;
}

int AVLTree::search(int id) const
{
    AVLNode* current = root;
    while (current != NULL)
    {
        if (id == current->id)
            return current->slot;
        if (id < current->id)
            current = current->left;
        else
            current = current->right;
    }
    return -1;
}

int AVLTree::getInorder(int ids[], int slots[]) const
{
    int position = 0;
    collectInorder(root, ids, slots, position);
    return position;
}

void AVLTree::displayStructure() const
{
    if (root == NULL)
    {
        cout << "The AVL Tree is empty." << endl;
        return;
    }
    cout << "Tree shape (root on the left, right subtree on top):" << endl;
    printSideways(root, 0);
}

void AVLTree::clear()
{
    destroy(root);
    root = NULL;
    count = 0;
}

int AVLTree::getHeight() const
{
    return height(root);
}

int AVLTree::getCount() const
{
    return count;
}

bool AVLTree::isEmpty() const
{
    return root == NULL;
}