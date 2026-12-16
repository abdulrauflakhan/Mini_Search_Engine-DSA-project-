#ifndef SEARCHENGINE_H
#define SEARCHENGINE_H

#include <string>
#include "Document.h"
#include "HashTable.h"
#include "AVLTree.h"
#include "Trie.h"
using namespace std;

const int MAX_TERMS = 10;
const int MAX_SUGGESTIONS = 20;

class SearchEngine
{
private:
    Document docs[MAX_DOCS];
    int docCount;
    int nextId;
    HashTable index;
    AVLTree idTree;
    Trie trie;
    string fileName;

    SearchEngine(const SearchEngine& other);
    SearchEngine& operator=(const SearchEngine& other);

    int findFreeSlot() const;
    void indexDocument(int slot);
    void rebuildWordIndexes();
    void rebuildAllIndexes();
    void saveToFile() const;

    int buildTerms(const string& query, string terms[], int maxTerms) const;
    void runTermSearch(string terms[], int termCount, bool useAnd);
    int phraseCount(int slot, const string& pattern) const;
    void showRanked(int scores[], bool matched[]);

public:
    SearchEngine();

    void loadFromFile();
    void saveDocuments() const;

    bool addDocument(const string& title, const string& content);
    void viewAllDocuments() const;
    bool documentExists(int id) const;
    bool updateDocument(int id, const string& newTitle, const string& newContent);
    bool deleteDocument(int id);

    void searchSingle(const string& query);
    void searchAnd(const string& query);
    void searchOr(const string& query);
    void searchPhrase(const string& phrase);
    void autocomplete(const string& prefix) const;
    void searchById(int id) const;
    void displayAVL() const;
    void displayStatistics() const;
};

#endif