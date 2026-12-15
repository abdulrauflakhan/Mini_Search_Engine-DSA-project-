#include <cstddef>
#include "HashTable.h"

HashTable::HashTable()
{
    for (int i = 0; i < TABLE_SIZE; i++)
        buckets[i] = NULL;
    wordCount = 0;
}

HashTable::~HashTable()
{
    clear();
}

int HashTable::hashFunction(const string& word) const
{
    unsigned long hash = 5381;
    for (int i = 0; i < (int)word.length(); i++)
        hash = hash * 33 + (unsigned char)word[i];
    return (int)(hash % TABLE_SIZE);
}

void HashTable::addWord(const string& word, int docId)
{
    int index = hashFunction(word);
    HashNode* current = buckets[index];
    while (current != NULL)
    {
        if (current->word == word)
        {
            current->list.addOrIncrease(docId);
            return;
        }
        current = current->next;
    }
    HashNode* newNode = new HashNode(word);
    newNode->list.addOrIncrease(docId);
    newNode->next = buckets[index];
    buckets[index] = newNode;
    wordCount++;
}

LinkedList* HashTable::getList(const string& word) const
{
    int index = hashFunction(word);
    HashNode* current = buckets[index];
    while (current != NULL)
    {
        if (current->word == word)
            return &(current->list);
        current = current->next;
    }
    return NULL;
}

void HashTable::clear()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        HashNode* current = buckets[i];
        while (current != NULL)
        {
            HashNode* temp = current;
            current = current->next;
            delete temp;
        }
        buckets[i] = NULL;
    }
    wordCount = 0;
}

int HashTable::getWordCount() const
{
    return wordCount;
}

int HashTable::getTotalReferences() const
{
    int total = 0;
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        HashNode* current = buckets[i];
        while (current != NULL)
        {
            total += current->list.getSize();
            current = current->next;
        }
    }
    return total;
}

int HashTable::getUsedBuckets() const
{
    int used = 0;
    for (int i = 0; i < TABLE_SIZE; i++)
        if (buckets[i] != NULL)
            used++;
    return used;
}

int HashTable::getLongestChain() const
{
    int longest = 0;
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        int length = 0;
        HashNode* current = buckets[i];
        while (current != NULL)
        {
            length++;
            current = current->next;
        }
        if (length > longest)
            longest = length;
    }
    return longest;
}