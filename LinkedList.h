#ifndef LINKEDLIST_H
#define LINKEDLIST_H

struct ListNode
{
    int docId;
    int frequency;
    ListNode* next;
};

class LinkedList
{
private:
    ListNode* head;
    int size;

    LinkedList(const LinkedList& other);
    LinkedList& operator=(const LinkedList& other);

public:
    LinkedList();
    ~LinkedList();

    void addOrIncrease(int docId);
    int getFrequency(int docId) const;
    ListNode* getHead() const;
    int getSize() const;
    bool isEmpty() const;
    void clear();
};

#endif