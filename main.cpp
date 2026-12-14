
#include <iostream>
#include "Document.h"
#include "AVLTree.h"
#include "LinkedList.h"

using namespace std;

int main()
{
    // =====================================
    // 1. TESTING DOCUMENT CLASS
    // =====================================

    cout << "\n========== DOCUMENT TEST ==========\n";

    Document doc1(30, "C++ Basics",
                  "Introduction to C++ programming");

    Document doc2(20, "DSA Guide",
                  "Data structures and algorithms");

    Document doc3(10, "Python Basics",
                  "Introduction to Python programming");

    doc1.display();
    doc2.display();
    doc3.display();


    // =====================================
    // 2. TESTING AVL TREE
    // =====================================

    cout << "\n========== AVL TREE TEST ==========\n";

    AVLTree tree;

    tree.insert(doc1.getID());
    tree.insert(doc2.getID());
    tree.insert(doc3.getID());

    tree.insert(40);
    tree.insert(50);
    tree.insert(25);

    cout << "Sorted Document IDs: ";
    tree.display();


    // =====================================
    // 3. TESTING LINKED LIST
    // =====================================

    cout << "\n========== LINKED LIST TEST ==========\n";

    LinkedList list;

    // Add document references
    list.addOrIncrease(doc1.getID());
    list.addOrIncrease(doc2.getID());
    list.addOrIncrease(doc1.getID());
    list.addOrIncrease(doc3.getID());
    list.addOrIncrease(doc1.getID());
    list.addOrIncrease(doc2.getID());

    // Display linked list
    cout << "\nDocument ID and Frequency:\n";

    ListNode* current = list.getHead();

    while (current != NULL)
    {
        cout << "Document ID: " << current->docId
             << " | Frequency: " << current->frequency
             << endl;

        current = current->next;
    }

    // Test frequency searching
    cout << "\nFrequency of Document 30: "
         << list.getFrequency(30) << endl;

    cout << "Frequency of Document 20: "
         << list.getFrequency(20) << endl;

    cout << "Frequency of Document 10: "
         << list.getFrequency(10) << endl;

    cout << "\nTotal Unique Documents: "
         << list.getSize() << endl;

    cout << "Is Linked List Empty? "
         << (list.isEmpty() ? "Yes" : "No") << endl;

    cout << "\n========== ALL TESTS COMPLETED ==========\n";

    return 0;
}
