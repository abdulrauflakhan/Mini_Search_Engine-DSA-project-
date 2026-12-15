#include <cstddef>
#include "Trie.h"

Trie::Trie()
{
    root = new TrieNode();
    wordCount = 0;
    nodeCount = 1;
}

Trie::~Trie()
{
    destroy(root);
}

int Trie::charToIndex(char c) const
{
    if (c >= 'a' && c <= 'z')
        return c - 'a';
    if (c >= '0' && c <= '9')
        return 26 + (c - '0');
    return -1;
}

char Trie::indexToChar(int index) const
{
    if (index < 26)
        return (char)('a' + index);
    return (char)('0' + (index - 26));
}

void Trie::collect(TrieNode* node, const string& current, string results[], int& count, int maxResults) const
{
    if (count >= maxResults)
        return;
    if (node->isEnd)
    {
        results[count] = current;
        count++;
    }
    for (int i = 0; i < ALPHABET_SIZE; i++)
    {
        if (node->children[i] != NULL)
            collect(node->children[i], current + indexToChar(i), results, count, maxResults);
    }
}

void Trie::destroy(TrieNode* node)
{
    if (node == NULL)
        return;
    for (int i = 0; i < ALPHABET_SIZE; i++)
        destroy(node->children[i]);
    delete node;
}

bool Trie::insert(const string& word)
{
    if (word.length() == 0)
        return false;
    TrieNode* current = root;
    for (int i = 0; i < (int)word.length(); i++)
    {
        int index = charToIndex(word[i]);
        if (index < 0)
            return false;
        if (current->children[index] == NULL)
        {
            current->children[index] = new TrieNode();
            nodeCount++;
        }
        current = current->children[index];
    }
    if (current->isEnd)
        return false;
    current->isEnd = true;
    wordCount++;
    return true;
}

bool Trie::search(const string& word) const
{
    if (word.length() == 0)
        return false;
    TrieNode* current = root;
    for (int i = 0; i < (int)word.length(); i++)
    {
        int index = charToIndex(word[i]);
        if (index < 0 || current->children[index] == NULL)
            return false;
        current = current->children[index];
    }
    return current->isEnd;
}

int Trie::getSuggestions(const string& prefix, string results[], int maxResults) const
{
    TrieNode* current = root;
    for (int i = 0; i < (int)prefix.length(); i++)
    {
        int index = charToIndex(prefix[i]);
        if (index < 0 || current->children[index] == NULL)
            return 0;
        current = current->children[index];
    }
    int count = 0;
    collect(current, prefix, results, count, maxResults);
    return count;
}

void Trie::clear()
{
    destroy(root);
    root = new TrieNode();
    wordCount = 0;
    nodeCount = 1;
}

int Trie::getWordCount() const
{
    return wordCount;
}

int Trie::getNodeCount() const
{
    return nodeCount;
}