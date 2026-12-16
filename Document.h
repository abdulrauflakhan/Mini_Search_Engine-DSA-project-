#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <string>
using namespace std;

const int MAX_DOCS = 100;

class Document
{
public:
    int id;
    string title;
    string content;
    bool active;

    Document();
    void set(int newId, const string& newTitle, const string& newContent);
    void clear();
    void display() const;
};

#endif