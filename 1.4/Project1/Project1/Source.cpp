#include <iostream>
#include <string>
#include "BinaryTree.h"

using namespace std;

static void printEntry(const DictEntry& entry)
{
    cout << "  [" << entry.english << "] => " << entry.ukrainian << endl;
}

static void demonstrateObjectsAndArrays()
{
    cout << "--- Demonstration of objects and arrays ---" << endl;

    BinaryTree dict1;
    dict1.Init();
    dict1.Insert("apple", "€блуко");
    dict1.Insert("book", "книга");
    dict1.Insert("cat", "к≥т");
    cout << "dict1 count: " << dict1.GetCount() << endl;
    dict1.Display();

    // —татичний масив об'Їкт≥в
    BinaryTree staticDicts[2];
    staticDicts[0].Init();
    staticDicts[0].Insert("sun", "сонце");
    staticDicts[1].Init();
    staticDicts[1].Insert("moon", "м≥с€ць");

    for (int i = 0; i < 2; ++i)
    {
        cout << "staticDicts[" << i << "]:" << endl;
        staticDicts[i].Display();
    }

    // ƒинам≥чний об'Їкт ≥ динам≥чний масив об'Їкт≥в
    BinaryTree* dynDict = new BinaryTree;
    dynDict->Init();
    dynDict->Insert("tree", "дерево");
    cout << "dynDict via toString():" << endl << dynDict->toString();

    BinaryTree* dynArr = new BinaryTree[2];
    dynArr[0].Init();
    dynArr[0].Insert("water", "вода");
    dynArr[1].Init();
    dynArr[1].Insert("fire", "вогонь");

    for (int i = 0; i < 2; ++i)
    {
        cout << "dynArr[" << i << "] sequential traversal:" << endl;
        dynArr[i].TraverseInOrder(printEntry);
    }

    delete dynDict;
    delete[] dynArr;
    cout << "-----------------------------------------" << endl;
}

int main()
{
    demonstrateObjectsAndArrays();

    BinaryTree dict;
    dict.Init();

    int choice = -1;
    do
    {
        cout << "\n=== English-Ukrainian Dictionary (Binary Tree) ===" << endl;
        cout << "1. Load dictionary from keyboard (Read)" << endl;
        cout << "2. Load dictionary from file" << endl;
        cout << "3. Add / update word (Insert)" << endl;
        cout << "4. Remove word (Remove)" << endl;
        cout << "5. Search word by key (Search)" << endl;
        cout << "6. Display dictionary (Display)" << endl;
        cout << "7. Sequential traversal (TraverseInOrder)" << endl;
        cout << "8. Show string representation (toString)" << endl;
        cout << "9. Reinitialize / clear dictionary (Init)" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1;
            continue;
        }
        cin.ignore(10000, '\n');

        if (choice == 1)
        {
            dict.Read();
        }
        else if (choice == 2)
        {
            string filename;
            cout << "Enter filename (format per line: english;ukrainian): ";
            getline(cin, filename);
            if (dict.LoadFromFile(filename))
                cout << "Loaded successfully. Entries: " << dict.GetCount() << endl;
            else
                cout << "Failed to open file!" << endl;
        }
        else if (choice == 3)
        {
            string eng, ukr;
            cout << "English word: ";
            getline(cin, eng);
            cout << "Ukrainian translation: ";
            getline(cin, ukr);
            if (dict.Insert(eng, ukr))
                cout << "Saved." << endl;
            else
                cout << "Invalid input (empty fields)." << endl;
        }
        else if (choice == 4)
        {
            string eng;
            cout << "English word to remove: ";
            getline(cin, eng);
            if (dict.Remove(eng))
                cout << "Removed." << endl;
            else
                cout << "Word not found." << endl;
        }
        else if (choice == 5)
        {
            string eng, ukr;
            cout << "English word to search: ";
            getline(cin, eng);
            if (dict.Search(eng, ukr))
                cout << "Translation: " << ukr << endl;
            else
                cout << "Word not found." << endl;
        }
        else if (choice == 6)
        {
            dict.Display();
        }
        else if (choice == 7)
        {
            cout << "Sequential traversal (alphabetical by key):" << endl;
            dict.TraverseInOrder(printEntry);
        }
        else if (choice == 8)
        {
            cout << dict.toString();
        }
        else if (choice == 9)
        {
            dict.Init();
            cout << "Dictionary cleared. Root is " << (dict.GetRoot() == nullptr ? "nullptr" : "non-null") << endl;
        }
    } while (choice != 0);

    return 0;
}