#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>
#include "LinkedList.h"
using namespace std;

const int TABLE_SIZE = 101;

struct HashNode
{
    string word;
    LinkedList list;
    HashNode* next;

    HashNode(const string& newWord)
    {
        word = newWord;
        next = 0;
    }
};

class HashTable
{
private:
    HashNode* buckets[TABLE_SIZE];
    int wordCount;

    HashTable(const HashTable& other);
    HashTable& operator=(const HashTable& other);

    int hashFunction(const string& word) const;

public:
    HashTable();
    ~HashTable();

    void addWord(const string& word, int docId);
    LinkedList* getList(const string& word) const;
    void clear();

    int getWordCount() const;
    int getTotalReferences() const;
    int getUsedBuckets() const;
    int getLongestChain() const;
};

#endif