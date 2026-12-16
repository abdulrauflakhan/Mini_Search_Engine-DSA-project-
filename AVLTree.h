#ifndef AVLTREE_H
#define AVLTREE_H

struct AVLNode
{
    int id;
    int slot;
    int height;
    AVLNode* left;
    AVLNode* right;
};

class AVLTree
{
private:
    AVLNode* root;
    int count;

    AVLTree(const AVLTree& other);
    AVLTree& operator=(const AVLTree& other);

    int maxOf(int a, int b) const;
    int height(AVLNode* node) const;
    int balanceFactor(AVLNode* node) const;
    void updateHeight(AVLNode* node);

    AVLNode* rotateLL(AVLNode* z);
    AVLNode* rotateRR(AVLNode* z);
    AVLNode* rotateLR(AVLNode* z);
    AVLNode* rotateRL(AVLNode* z);
    AVLNode* balance(AVLNode* node);

    AVLNode* insertNode(AVLNode* node, int id, int slot, bool& inserted);
    AVLNode* deleteNode(AVLNode* node, int id, bool& deleted);
    AVLNode* minNode(AVLNode* node) const;
    void collectInorder(AVLNode* node, int ids[], int slots[], int& position) const;
    void printSideways(AVLNode* node, int level) const;
    void destroy(AVLNode* node);

public:
    AVLTree();
    ~AVLTree();

    bool insert(int id, int slot);
    bool remove(int id);
    int search(int id) const;
    int getInorder(int ids[], int slots[]) const;
    void displayStructure() const;
    void clear();

    int getHeight() const;
    int getCount() const;
    bool isEmpty() const;
};

#endif