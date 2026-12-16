#include <iostream>
#include "SearchEngine.h"
#include "Utility.h"
using namespace std;

void showMenu()
{
    cout << endl;
    cout << "========== MINI SEARCH ENGINE ==========" << endl;
    cout << endl;
    cout << "1.  Add Document" << endl;
    cout << "2.  View All Documents" << endl;
    cout << "3.  Update Document" << endl;
    cout << "4.  Delete Document" << endl;
    cout << "5.  Search Single Keyword" << endl;
    cout << "6.  Search Multiple Keywords (AND)" << endl;
    cout << "7.  Search Multiple Keywords (OR)" << endl;
    cout << "8.  Exact Phrase Search" << endl;
    cout << "9.  Autocomplete" << endl;
    cout << "10. Search Document by ID (AVL Tree)" << endl;
    cout << "11. Display AVL Tree (Inorder)" << endl;
    cout << "12. Display Index Statistics" << endl;
    cout << "13. Save Documents" << endl;
    cout << "0.  Exit" << endl;
    cout << endl;
    cout << "========================================" << endl;
}

string readLine(const string& prompt)
{
    string line;
    cout << prompt;
    getline(cin, line);
    return trim(line);
}

int main()
{
    SearchEngine engine;
    engine.loadFromFile();

    int choice = -1;
    while (choice != 0)
    {
        showMenu();
        string input = readLine("Enter your choice: ");
        if (cin.fail())
        {
            cout << endl << "Input closed. Exiting." << endl;
            break;
        }
        choice = stringToInt(input);
        cout << endl;

        if (choice == 1)
        {
            string title = readLine("Enter title   : ");
            string content = readLine("Enter content : ");
            engine.addDocument(title, content);
        }
        else if (choice == 2)
        {
            engine.viewAllDocuments();
        }
        else if (choice == 3)
        {
            int id = stringToInt(readLine("Enter document ID to update: "));
            if (!engine.documentExists(id))
                cout << "No document found with that ID." << endl;
            else
            {
                cout << "Leave a field empty to keep the old value." << endl;
                string title = readLine("New title   : ");
                string content = readLine("New content : ");
                engine.updateDocument(id, title, content);
            }
        }
        else if (choice == 4)
        {
            int id = stringToInt(readLine("Enter document ID to delete: "));
            engine.deleteDocument(id);
        }
        else if (choice == 5)
        {
            engine.searchSingle(readLine("Enter keyword: "));
        }
        else if (choice == 6)
        {
            engine.searchAnd(readLine("Enter keywords (example: programming AND computer): "));
        }
        else if (choice == 7)
        {
            engine.searchOr(readLine("Enter keywords (example: programming OR computer): "));
        }
        else if (choice == 8)
        {
            engine.searchPhrase(readLine("Enter exact phrase (example: \"data structures\"): "));
        }
        else if (choice == 9)
        {
            engine.autocomplete(readLine("Enter prefix: "));
        }
        else if (choice == 10)
        {
            int id = stringToInt(readLine("Enter document ID: "));
            engine.searchById(id);
        }
        else if (choice == 11)
        {
            engine.displayAVL();
        }
        else if (choice == 12)
        {
            engine.displayStatistics();
        }
        else if (choice == 13)
        {
            engine.saveDocuments();
        }
        else if (choice == 0)
        {
            engine.saveDocuments();
            cout << "Goodbye!" << endl;
        }
        else
        {
            cout << "Invalid choice. Please try again." << endl;
        }
    }
    return 0;
}