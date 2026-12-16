#include <iostream>
#include <fstream>
#include "SearchEngine.h"
#include "MaxHeap.h"
#include "Utility.h"
using namespace std;

SearchEngine::SearchEngine()
{
    docCount = 0;
    nextId = 1;
    fileName = "documents.dat";
}

int SearchEngine::findFreeSlot() const
{
    for (int i = 0; i < MAX_DOCS; i++)
        if (!docs[i].active)
            return i;
    return -1;
}

void SearchEngine::indexDocument(int slot)
{
    string text = docs[slot].title + " " + docs[slot].content;
    int total = countWords(text);
    if (total == 0)
        return;
    string* words = new string[total];
    splitWords(text, words, total);
    for (int i = 0; i < total; i++)
    {
        index.addWord(words[i], docs[slot].id);
        trie.insert(words[i]);
    }
    delete[] words;
}

void SearchEngine::rebuildWordIndexes()
{
    index.clear();
    trie.clear();
    for (int i = 0; i < MAX_DOCS; i++)
        if (docs[i].active)
            indexDocument(i);
}

void SearchEngine::rebuildAllIndexes()
{
    idTree.clear();
    for (int i = 0; i < MAX_DOCS; i++)
        if (docs[i].active)
            idTree.insert(docs[i].id, i);
    rebuildWordIndexes();
}

void SearchEngine::saveToFile() const
{
    ofstream file(fileName.c_str());
    if (!file)
    {
        cout << "Error: could not open " << fileName << " for writing." << endl;
        return;
    }
    file << nextId << endl;
    file << docCount << endl;
    for (int i = 0; i < MAX_DOCS; i++)
    {
        if (docs[i].active)
        {
            file << docs[i].id << endl;
            file << docs[i].title << endl;
            file << docs[i].content << endl;
        }
    }
    file.close();
}

void SearchEngine::saveDocuments() const
{
    saveToFile();
    cout << "Saved " << docCount << " document(s) to " << fileName << "." << endl;
}

void SearchEngine::loadFromFile()
{
    ifstream file(fileName.c_str());
    if (!file)
    {
        cout << "No saved documents found. Starting with an empty search engine." << endl;
        return;
    }

    string line;
    getline(file, line);
    int savedNextId = stringToInt(line);
    getline(file, line);
    int total = stringToInt(line);
    if (savedNextId < 1)
        savedNextId = 1;
    if (total < 0)
        total = 0;

    int loaded = 0;
    for (int i = 0; i < total && loaded < MAX_DOCS; i++)
    {
        string idLine, title, content;
        if (!getline(file, idLine))
            break;
        if (!getline(file, title))
            break;
        if (!getline(file, content))
            break;
        int id = stringToInt(idLine);
        if (id < 1)
            continue;
        docs[loaded].set(id, title, content);
        loaded++;
        if (id >= savedNextId)
            savedNextId = id + 1;
    }
    file.close();

    docCount = loaded;
    nextId = savedNextId;
    rebuildAllIndexes();
    cout << "Loaded " << docCount << " document(s) from " << fileName << "." << endl;
}

bool SearchEngine::addDocument(const string& title, const string& content)
{
    string cleanTitle = trim(title);
    string cleanContent = trim(content);
    if (cleanTitle == "" || cleanContent == "")
    {
        cout << "Title and content cannot be empty." << endl;
        return false;
    }
    int slot = findFreeSlot();
    if (slot < 0)
    {
        cout << "Document array is full (maximum " << MAX_DOCS << " documents)." << endl;
        return false;
    }
    int id = nextId;
    nextId++;
    docs[slot].set(id, cleanTitle, cleanContent);
    docCount++;
    idTree.insert(id, slot);
    indexDocument(slot);
    saveToFile();
    cout << "Document added successfully with ID " << id << "." << endl;
    return true;
}

void SearchEngine::viewAllDocuments() const
{
    if (docCount == 0)
    {
        cout << "There are no documents yet." << endl;
        return;
    }
    int ids[MAX_DOCS];
    int slots[MAX_DOCS];
    int total = idTree.getInorder(ids, slots);
    cout << "Total documents: " << total << endl;
    for (int i = 0; i < total; i++)
    {
        cout << "----------------------------------------" << endl;
        docs[slots[i]].display();
    }
    cout << "----------------------------------------" << endl;
}

bool SearchEngine::documentExists(int id) const
{
    return idTree.search(id) >= 0;
}

bool SearchEngine::updateDocument(int id, const string& newTitle, const string& newContent)
{
    int slot = idTree.search(id);
    if (slot < 0)
    {
        cout << "No document found with ID " << id << "." << endl;
        return false;
    }
    string cleanTitle = trim(newTitle);
    string cleanContent = trim(newContent);
    if (cleanTitle != "")
        docs[slot].title = cleanTitle;
    if (cleanContent != "")
        docs[slot].content = cleanContent;
    rebuildWordIndexes();
    saveToFile();
    cout << "Document " << id << " updated and re-indexed." << endl;
    return true;
}

bool SearchEngine::deleteDocument(int id)
{
    int slot = idTree.search(id);
    if (slot < 0)
    {
        cout << "No document found with ID " << id << "." << endl;
        return false;
    }
    docs[slot].clear();
    docCount--;
    idTree.remove(id);
    rebuildWordIndexes();
    saveToFile();
    cout << "Document " << id << " deleted and indexes rebuilt." << endl;
    return true;
}

int SearchEngine::buildTerms(const string& query, string terms[], int maxTerms) const
{
    string cleaned = removeOperators(query);
    int total = countWords(cleaned);
    if (total == 0)
        return 0;
    string* words = new string[total];
    splitWords(cleaned, words, total);
    int count = 0;
    for (int i = 0; i < total && count < maxTerms; i++)
    {
        bool duplicate = false;
        for (int j = 0; j < count; j++)
            if (terms[j] == words[i])
                duplicate = true;
        if (!duplicate)
        {
            terms[count] = words[i];
            count++;
        }
    }
    delete[] words;
    return count;
}

void SearchEngine::showRanked(int scores[], bool matched[])
{
    MaxHeap heap;
    int found = 0;
    for (int i = 0; i < MAX_DOCS; i++)
    {
        if (matched[i])
        {
            HeapItem item;
            item.docId = docs[i].id;
            item.score = scores[i];
            heap.insert(item);
            found++;
        }
    }
    if (found == 0)
    {
        cout << "No matching documents found." << endl;
        return;
    }
    cout << found << " document(s) found (most relevant first):" << endl;
    cout << "----------------------------------------" << endl;
    int rank = 1;
    HeapItem top;
    while (heap.extractMax(top))
    {
        int slot = idTree.search(top.docId);
        cout << rank << ". [ID " << top.docId << "] " << docs[slot].title
             << "   (Score: " << top.score << ")" << endl;
        cout << "   " << shortText(docs[slot].content, 70) << endl;
        rank++;
    }
}

void SearchEngine::runTermSearch(string terms[], int termCount, bool useAnd)
{
    int scores[MAX_DOCS];
    int hits[MAX_DOCS];
    bool matched[MAX_DOCS];
    for (int i = 0; i < MAX_DOCS; i++)
    {
        scores[i] = 0;
        hits[i] = 0;
        matched[i] = false;
    }

    for (int t = 0; t < termCount; t++)
    {
        LinkedList* list = index.getList(terms[t]);
        if (list == NULL)
            continue;
        ListNode* current = list->getHead();
        while (current != NULL)
        {
            int slot = idTree.search(current->docId);
            if (slot >= 0)
            {
                scores[slot] += current->frequency;
                hits[slot]++;
            }
            current = current->next;
        }
    }

    for (int i = 0; i < MAX_DOCS; i++)
    {
        if (!docs[i].active)
            continue;
        if (useAnd)
            matched[i] = (hits[i] == termCount);
        else
            matched[i] = (hits[i] > 0);
    }
    showRanked(scores, matched);
}

void SearchEngine::searchSingle(const string& query)
{
    string terms[MAX_TERMS];
    int termCount = buildTerms(query, terms, MAX_TERMS);
    if (termCount == 0)
    {
        cout << "Please enter a valid keyword." << endl;
        return;
    }
    if (termCount > 1)
        cout << "Only the first word is used for single keyword search." << endl;
    cout << "Searching for: " << terms[0] << endl;
    runTermSearch(terms, 1, false);
}

void SearchEngine::searchAnd(const string& query)
{
    string terms[MAX_TERMS];
    int termCount = buildTerms(query, terms, MAX_TERMS);
    if (termCount == 0)
    {
        cout << "Please enter at least one valid keyword." << endl;
        return;
    }
    cout << "AND search for:";
    for (int i = 0; i < termCount; i++)
        cout << " " << terms[i];
    cout << endl;
    runTermSearch(terms, termCount, true);
}

void SearchEngine::searchOr(const string& query)
{
    string terms[MAX_TERMS];
    int termCount = buildTerms(query, terms, MAX_TERMS);
    if (termCount == 0)
    {
        cout << "Please enter at least one valid keyword." << endl;
        return;
    }
    cout << "OR search for:";
    for (int i = 0; i < termCount; i++)
        cout << " " << terms[i];
    cout << endl;
    runTermSearch(terms, termCount, false);
}

int SearchEngine::phraseCount(int slot, const string& pattern) const
{
    string title = " " + normalizeText(docs[slot].title) + " ";
    string content = " " + normalizeText(docs[slot].content) + " ";
    return countOccurrences(title, pattern) + countOccurrences(content, pattern);
}

void SearchEngine::searchPhrase(const string& phrase)
{
    string cleaned = normalizeText(phrase);
    if (cleaned == "")
    {
        cout << "Please enter a valid phrase." << endl;
        return;
    }
    string pattern = " " + cleaned + " ";
    string firstWord = cleaned;
    size_t space = cleaned.find(' ');
    if (space != string::npos)
        firstWord = cleaned.substr(0, space);

    cout << "Phrase search for: \"" << cleaned << "\" (score = times the phrase appears)" << endl;

    int scores[MAX_DOCS];
    bool matched[MAX_DOCS];
    for (int i = 0; i < MAX_DOCS; i++)
    {
        scores[i] = 0;
        matched[i] = false;
    }

    LinkedList* list = index.getList(firstWord);
    if (list != NULL)
    {
        ListNode* current = list->getHead();
        while (current != NULL)
        {
            int slot = idTree.search(current->docId);
            if (slot >= 0)
            {
                int times = phraseCount(slot, pattern);
                if (times > 0)
                {
                    scores[slot] = times;
                    matched[slot] = true;
                }
            }
            current = current->next;
        }
    }
    showRanked(scores, matched);
}

void SearchEngine::autocomplete(const string& prefix) const
{
    string cleaned = normalizeText(prefix);
    size_t space = cleaned.find(' ');
    if (space != string::npos)
        cleaned = cleaned.substr(0, space);
    if (cleaned == "")
    {
        cout << "Please enter a valid prefix." << endl;
        return;
    }
    string results[MAX_SUGGESTIONS];
    int total = trie.getSuggestions(cleaned, results, MAX_SUGGESTIONS);
    if (total == 0)
    {
        cout << "No suggestions found for \"" << cleaned << "\"." << endl;
        return;
    }
    cout << "Suggestions for \"" << cleaned << "\":" << endl;
    for (int i = 0; i < total; i++)
    {
        LinkedList* list = index.getList(results[i]);
        int docsWithWord = 0;
        if (list != NULL)
            docsWithWord = list->getSize();
        cout << "  " << (i + 1) << ". " << results[i] << "  (in " << docsWithWord << " document(s))" << endl;
    }
}

void SearchEngine::searchById(int id) const
{
    int slot = idTree.search(id);
    if (slot < 0)
    {
        cout << "No document found with ID " << id << "." << endl;
        return;
    }
    cout << "Document found using the AVL Tree:" << endl;
    cout << "----------------------------------------" << endl;
    docs[slot].display();
    cout << "----------------------------------------" << endl;
}

void SearchEngine::displayAVL() const
{
    if (idTree.isEmpty())
    {
        cout << "The AVL Tree is empty." << endl;
        return;
    }
    int ids[MAX_DOCS];
    int slots[MAX_DOCS];
    int total = idTree.getInorder(ids, slots);
    cout << "Inorder traversal (sorted by ID):" << endl;
    for (int i = 0; i < total; i++)
        cout << "  ID " << ids[i] << " -> " << docs[slots[i]].title << endl;
    cout << endl;
    idTree.displayStructure();
    cout << endl;
    cout << "Nodes: " << idTree.getCount() << ", Tree height: " << idTree.getHeight() << endl;
}

void SearchEngine::displayStatistics() const
{
    int buckets = TABLE_SIZE;
    int used = index.getUsedBuckets();
    int words = index.getWordCount();
    cout << "========== INDEX STATISTICS ==========" << endl;
    cout << "Documents stored (Array)      : " << docCount << " / " << MAX_DOCS << endl;
    cout << "Next document ID              : " << nextId << endl;
    cout << "Unique words (Hash Table)     : " << words << endl;
    cout << "Document references (Lists)   : " << index.getTotalReferences() << endl;
    cout << "Hash buckets used             : " << used << " / " << buckets << endl;
    cout << "Longest chain in Hash Table   : " << index.getLongestChain() << endl;
    cout << "Words in Trie                 : " << trie.getWordCount() << endl;
    cout << "Nodes in Trie                 : " << trie.getNodeCount() << endl;
    cout << "Nodes in AVL Tree             : " << idTree.getCount() << endl;
    cout << "Height of AVL Tree            : " << idTree.getHeight() << endl;
    cout << "======================================" << endl;
}