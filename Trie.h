#ifndef TRIE_H
#define TRIE_H

#include <string>
using namespace std;

const int ALPHABET_SIZE = 36;

struct TrieNode
{
    TrieNode* children[ALPHABET_SIZE];
    bool isEnd;

    TrieNode()
    {
        for (int i = 0; i < ALPHABET_SIZE; i++)
            children[i] = 0;
        isEnd = false;
    }
};

class Trie
{
private:
    TrieNode* root;
    int wordCount;
    int nodeCount;

    Trie(const Trie& other);
    Trie& operator=(const Trie& other);

    int charToIndex(char c) const;
    char indexToChar(int index) const;
    void collect(TrieNode* node, const string& current, string results[], int& count, int maxResults) const;
    void destroy(TrieNode* node);

public:
    Trie();
    ~Trie();

    bool insert(const string& word);
    bool search(const string& word) const;
    int getSuggestions(const string& prefix, string results[], int maxResults) const;
    void clear();

    int getWordCount() const;
    int getNodeCount() const;
};

#endif