#ifndef MAXHEAP_H
#define MAXHEAP_H

#include "Document.h"

struct HeapItem
{
    int docId;
    int score;
};

class MaxHeap
{
private:
    HeapItem items[MAX_DOCS];
    int size;

    bool isHigher(const HeapItem& a, const HeapItem& b) const;
    void swapItems(int i, int j);
    void heapifyUp(int index);
    void heapifyDown(int index);

public:
    MaxHeap();

    bool insert(const HeapItem& item);
    bool extractMax(HeapItem& result);
    bool isEmpty() const;
    bool isFull() const;
    int getSize() const;
};

#endif