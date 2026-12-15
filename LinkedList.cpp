#include <cstddef>
#include "LinkedList.h"

LinkedList::LinkedList()
{
    head = NULL;
    size = 0;
}

LinkedList::~LinkedList()
{
    clear();
}

void LinkedList::addOrIncrease(int docId)
{
    ListNode* current = head;
    while (current != NULL)
    {
        if (current->docId == docId)
        {
            current->frequency++;
            return;
        }
        current = current->next;
    }
    ListNode* newNode = new ListNode;
    newNode->docId = docId;
    newNode->frequency = 1;
    newNode->next = head;
    head = newNode;
    size++;
}

int LinkedList::getFrequency(int docId) const
{
    ListNode* current = head;
    while (current != NULL)
    {
        if (current->docId == docId)
            return current->frequency;
        current = current->next;
    }
    return 0;
}

ListNode* LinkedList::getHead() const
{
    return head;
}

int LinkedList::getSize() const
{
    return size;
}

bool LinkedList::isEmpty() const
{
    return head == NULL;
}

void LinkedList::clear()
{
    while (head != NULL)
    {
        ListNode* temp = head;
        head = head->next;
        delete temp;
    }
    size = 0;
}