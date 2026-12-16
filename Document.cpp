#include <iostream>
#include "Document.h"
using namespace std;

Document::Document()
{
    id = 0;
    title = "";
    content = "";
    active = false;
}

void Document::set(int newId, const string& newTitle, const string& newContent)
{
    id = newId;
    title = newTitle;
    content = newContent;
    active = true;
}

void Document::clear()
{
    id = 0;
    title = "";
    content = "";
    active = false;
}

void Document::display() const
{
    cout << "ID      : " << id << endl;
    cout << "Title   : " << title << endl;
    cout << "Content : " << content << endl;
}