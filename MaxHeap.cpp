#include "MaxHeap.h"

MaxHeap::MaxHeap()
{
    size = 0;
}

bool MaxHeap::isHigher(const HeapItem& a, const HeapItem& b) const
{
    if (a.score != b.score)
        return a.score > b.score;
    return a.docId < b.docId;
}

void MaxHeap::swapItems(int i, int j)
{
    HeapItem temp = items[i];
    items[i] = items[j];
    items[j] = temp;
}

void MaxHeap::heapifyUp(int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;
        if (isHigher(items[index], items[parent]))
        {
            swapItems(index, parent);
            index = parent;
        }
        else
            break;
    }
}

void MaxHeap::heapifyDown(int index)
{
    while (true)
    {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int largest = index;

        if (left < size && isHigher(items[left], items[largest]))
            largest = left;
        if (right < size && isHigher(items[right], items[largest]))
            largest = right;

        if (largest == index)
            break;
        swapItems(index, largest);
        index = largest;
    }
}

bool MaxHeap::insert(const HeapItem& item)
{
    if (isFull())
        return false;
    items[size] = item;
    heapifyUp(size);
    size++;
    return true;
}

bool MaxHeap::extractMax(HeapItem& result)
{
    if (isEmpty())
        return false;
    result = items[0];
    size--;
    items[0] = items[size];
    heapifyDown(0);
    return true;
}

bool MaxHeap::isEmpty() const
{
    return size == 0;
}

bool MaxHeap::isFull() const
{
    return size == MAX_DOCS;
}

int MaxHeap::getSize() const
{
    return size;
}