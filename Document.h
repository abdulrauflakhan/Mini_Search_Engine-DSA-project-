
#ifndef DOCUMENT_H
#define DOCUMENT_H

class Document {
private:
    int id;
    char title[100];
    char content[1000];

public:
    Document();

    Document(int documentID, const char documentTitle[],
             const char documentContent[]);

    void setID(int documentID);
    void setTitle(const char documentTitle[]);
    void setContent(const char documentContent[]);

    int getID();
    char* getTitle();
    char* getContent();

    void display();
};

#endif
