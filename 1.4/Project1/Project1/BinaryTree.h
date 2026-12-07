#pragma once
#include <string>

struct DictEntry
{
    std::string english;
    std::string ukrainian;

    DictEntry(const std::string& eng = "", const std::string& ukr = "")
        : english(eng), ukrainian(ukr) {
    }
};

struct TreeNode
{
    DictEntry data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(const DictEntry& entry, TreeNode* l = nullptr, TreeNode* r = nullptr)
        : data(entry), left(l), right(r) {
    }
};

class BinaryTree
{
private:
    TreeNode* root;
    int count;

    void clearNode(TreeNode* node);
    TreeNode* insertNode(TreeNode* node, const DictEntry& entry, bool& inserted);
    TreeNode* removeNode(TreeNode* node, const std::string& key, bool& removed);
    TreeNode* findMin(TreeNode* node) const;
    const TreeNode* searchNode(const TreeNode* node, const std::string& key) const;
    void traverseInOrderNode(const TreeNode* node, void (*visit)(const DictEntry&)) const;
    void buildStringNode(const TreeNode* node, std::string& out) const;
    int countNodes(const TreeNode* node) const;
    bool isValidSubtree(const TreeNode* node, bool allowEmpty) const;

public:
    BinaryTree();
    ~BinaryTree();

    TreeNode* GetRoot() const { return root; }
    int GetCount() const { return count; }

    bool SetRoot(TreeNode* newRoot);
    bool SetCount(int newCount);

    bool Init(TreeNode* newRoot = nullptr, int newCount = 0);
    void Read();
    void Display() const;
    std::string toString() const;

    bool Insert(const std::string& english, const std::string& ukrainian);
    bool Remove(const std::string& english);
    bool Search(const std::string& english, std::string& ukrainianOut) const;
    void TraverseInOrder(void (*visit)(const DictEntry&)) const;
    bool LoadFromFile(const std::string& filename);
    bool SaveToFile(const std::string& filename) const;
};