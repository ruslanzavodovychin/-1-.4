#include "BinaryTree.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

BinaryTree::BinaryTree()
    : root(nullptr), count(0)
{
}

BinaryTree::~BinaryTree()
{
    clearNode(root);
    root = nullptr;
    count = 0;
}

void BinaryTree::clearNode(TreeNode* node)
{
    if (node == nullptr)
        return;

    clearNode(node->left);
    clearNode(node->right);
    delete node;
}

int BinaryTree::countNodes(const TreeNode* node) const
{
    if (node == nullptr)
        return 0;

    return 1 + countNodes(node->left) + countNodes(node->right);
}

bool BinaryTree::isValidSubtree(const TreeNode* node, bool allowEmpty) const
{
    if (node == nullptr)
        return allowEmpty;

    if (node->data.english.empty() || node->data.ukrainian.empty())
        return false;

    if (node->left != nullptr && node->left->data.english >= node->data.english)
        return false;

    if (node->right != nullptr && node->right->data.english <= node->data.english)
        return false;

    return isValidSubtree(node->left, true) && isValidSubtree(node->right, true);
}

bool BinaryTree::SetRoot(TreeNode* newRoot)
{
    if (!isValidSubtree(newRoot, true))
    {
        return false;
    }

    if (newRoot != root)
    {
        clearNode(root);
        root = newRoot;
    }

    count = countNodes(root);
    return true;
}

bool BinaryTree::SetCount(int newCount)
{
    int actualCount = countNodes(root);
    if (newCount < 0 || newCount != actualCount)
    {
        count = actualCount;
        return false;
    }

    count = newCount;
    return true;
}

bool BinaryTree::Init(TreeNode* newRoot, int newCount)
{
    bool okRoot = SetRoot(newRoot);
    bool okCount = SetCount(newCount);
    return okRoot && okCount;
}

void BinaryTree::Read()
{
    clearNode(root);
    root = nullptr;
    count = 0;

    int n = 0;
    do
    {
        cout << "Enter number of dictionary entries (>= 0): ";
        if (!(cin >> n))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            n = -1;
        }
    } while (n < 0);

    cin.ignore(10000, '\n');

    for (int i = 0; i < n; ++i)
    {
        string eng, ukr;
        do
        {
            cout << "Entry [" << i + 1 << "] English word: ";
            getline(cin, eng);
        } while (eng.empty());

        do
        {
            cout << "Entry [" << i + 1 << "] Ukrainian translation: ";
            getline(cin, ukr);
        } while (ukr.empty());

        Insert(eng, ukr);
    }
}

void BinaryTree::buildStringNode(const TreeNode* node, string& out) const
{
    if (node == nullptr)
        return;

    buildStringNode(node->left, out);
    out += node->data.english + " - " + node->data.ukrainian + "\n";
    buildStringNode(node->right, out);
}

string BinaryTree::toString() const
{
    if (root == nullptr)
        return "[Dictionary is empty]\n";

    string result;
    buildStringNode(root, result);
    return result;
}

void BinaryTree::Display() const
{
    cout << toString();
}

TreeNode* BinaryTree::insertNode(TreeNode* node, const DictEntry& entry, bool& inserted)
{
    if (node == nullptr)
    {
        inserted = true;
        return new TreeNode(entry);
    }

    if (entry.english < node->data.english)
    {
        node->left = insertNode(node->left, entry, inserted);
    }
    else if (entry.english > node->data.english)
    {
        node->right = insertNode(node->right, entry, inserted);
    }
    else
    {
        // Оновлення перекладу для існуючого ключа
        node->data.ukrainian = entry.ukrainian;
        inserted = false;
    }

    return node;
}

bool BinaryTree::Insert(const string& english, const string& ukrainian)
{
    if (english.empty() || ukrainian.empty())
        return false;

    bool inserted = false;
    root = insertNode(root, DictEntry(english, ukrainian), inserted);
    if (inserted)
    {
        ++count;
    }
    return true;
}

TreeNode* BinaryTree::findMin(TreeNode* node) const
{
    while (node != nullptr && node->left != nullptr)
    {
        node = node->left;
    }
    return node;
}

TreeNode* BinaryTree::removeNode(TreeNode* node, const string& key, bool& removed)
{
    if (node == nullptr)
        return nullptr;

    if (key < node->data.english)
    {
        node->left = removeNode(node->left, key, removed);
    }
    else if (key > node->data.english)
    {
        node->right = removeNode(node->right, key, removed);
    }
    else
    {
        removed = true;
        if (node->left == nullptr)
        {
            TreeNode* temp = node->right;
            delete node;
            return temp;
        }
        if (node->right == nullptr)
        {
            TreeNode* temp = node->left;
            delete node;
            return temp;
        }

        TreeNode* minRight = findMin(node->right);
        node->data = minRight->data;
        node->right = removeNode(node->right, minRight->data.english, removed);
    }

    return node;
}

bool BinaryTree::Remove(const string& english)
{
    if (english.empty() || root == nullptr)
        return false;

    bool removed = false;
    root = removeNode(root, english, removed);
    if (removed)
    {
        --count;
    }
    return removed;
}

const TreeNode* BinaryTree::searchNode(const TreeNode* node, const string& key) const
{
    if (node == nullptr)
        return nullptr;

    if (key == node->data.english)
        return node;
    if (key < node->data.english)
        return searchNode(node->left, key);

    return searchNode(node->right, key);
}

bool BinaryTree::Search(const string& english, string& ukrainianOut) const
{
    const TreeNode* found = searchNode(root, english);
    if (found == nullptr)
        return false;

    ukrainianOut = found->data.ukrainian;
    return true;
}

void BinaryTree::traverseInOrderNode(const TreeNode* node, void (*visit)(const DictEntry&)) const
{
    if (node == nullptr || visit == nullptr)
        return;

    traverseInOrderNode(node->left, visit);
    visit(node->data);
    traverseInOrderNode(node->right, visit);
}

void BinaryTree::TraverseInOrder(void (*visit)(const DictEntry&)) const
{
    traverseInOrderNode(root, visit);
}

bool BinaryTree::LoadFromFile(const string& filename)
{
    ifstream fin(filename);
    if (!fin.is_open())
        return false;

    clearNode(root);
    root = nullptr;
    count = 0;

    string line;
    while (getline(fin, line))
    {
        if (line.empty())
            continue;

        size_t sep = line.find(';');
        if (sep == string::npos)
            continue;

        string eng = line.substr(0, sep);
        string ukr = line.substr(sep + 1);
        Insert(eng, ukr);
    }

    fin.close();
    return true;
}

bool BinaryTree::SaveToFile(const string& filename) const
{
    ofstream fout(filename);
    if (!fout.is_open())
        return false;

    string lines = toString();
    if (root != nullptr)
    {
        fout << lines;
    }

    fout.close();
    return true;
}