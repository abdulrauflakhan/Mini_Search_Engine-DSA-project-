
#include <iostream>
#include <cstring>
#include "Document.h"

using namespace std;

// Default constructor
Document::Document() {
    id = 0;
    strcpy(title, "");
    strcpy(content, "");
}

// Parameterized constructor
Document::Document(int documentID, const char documentTitle[],
                   const char documentContent[]) {

    id = documentID;
    strcpy(title, documentTitle);
    strcpy(content, documentContent);
}

// Setters
void Document::setID(int documentID) {
    id = documentID;
}

void Document::setTitle(const char documentTitle[]) {
    strcpy(title, documentTitle);
}

void Document::setContent(const char documentContent[]) {
    strcpy(content, documentContent);
}

// Getters
int Document::getID() {
    return id;
}

char* Document::getTitle() {
    return title;
}

char* Document::getContent() {
    return content;
}

// Display document
void Document::display() {
    cout << "\nDocument ID: " << id;
    cout << "\nTitle: " << title;
    cout << "\nContent: " << content << endl;
}
