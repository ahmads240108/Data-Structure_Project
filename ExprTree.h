#ifndef EXPRTREE_H
#define EXPRTREE_H

#include <string>
#include <vector>
#include <unordered_map>
#include <cctype>
#include "LLStack.h"

using namespace std;

template <class TreeElement>
class ExprTree {
public:
    class TreeNode {
    public:
        TreeElement data;
        TreeNode* left;
        TreeNode* right;

        TreeNode(TreeElement value, TreeNode* l = nullptr, TreeNode* r = nullptr)
            : data(value), left(l), right(r) {}
    };

    typedef TreeNode* TreeNodePointer;

private:
    TreeNodePointer myRoot;

    void destroy(TreeNodePointer ptr);
    int evalHelper(TreeNodePointer ptr, unordered_map<string, int>& vars) const;
    bool isOp(const string& s) const;

public:
    ExprTree();
    ~ExprTree();

    bool empty() const;
    void buildFromPostfix(const vector<TreeElement>& postfix);
    int evalTree(unordered_map<string, int>& vars) const;
};

template <class TreeElement>
ExprTree<TreeElement>::ExprTree() : myRoot(nullptr) {}

template <class TreeElement>
ExprTree<TreeElement>::~ExprTree() {
    destroy(myRoot);
}

template <class TreeElement>
void ExprTree<TreeElement>::destroy(TreeNodePointer ptr) {
    if (ptr != nullptr) {
        destroy(ptr->left);
        destroy(ptr->right);
        delete ptr;
    }
}

template <class TreeElement>
bool ExprTree<TreeElement>::empty() const {
    return myRoot == nullptr;
}

template <class TreeElement>
bool ExprTree<TreeElement>::isOp(const string& s) const {
    return s == "+" || s == "-" || s == "*" || s == "/";
}

// 5. BUILD BINARY TREE FROM POSTFIX (LLStack + ExprTree)
template <class TreeElement>
void ExprTree<TreeElement>::buildFromPostfix(const vector<TreeElement>& postfix) {
    destroy(myRoot);
    myRoot = nullptr;

    LLStack<TreeNodePointer> st;
    for (const TreeElement& t : postfix) {
        if (isOp(t)) {
            TreeNodePointer right = st.top(); st.pop();
            TreeNodePointer left = st.top(); st.pop();
            TreeNodePointer root = new TreeNode(t, left, right);
            st.push(root);
        }
        else {
            st.push(new TreeNode(t));
        }
    }

    if (!st.empty()) {
        myRoot = st.top();
        st.pop();
    }
}

// 6. EVALUATE USING BINARY TREE
template <class TreeElement>
int ExprTree<TreeElement>::evalTree(unordered_map<string, int>& vars) const {
    return evalHelper(myRoot, vars);
}

template <class TreeElement>
int ExprTree<TreeElement>::evalHelper(TreeNodePointer ptr, unordered_map<string, int>& vars) const {
    if (ptr == nullptr) return 0;

    if (!isOp(ptr->data)) {
        if (isalpha(ptr->data[0])) return vars[ptr->data];
        return stoi(ptr->data);
    }

    int a = evalHelper(ptr->left, vars);
    int b = evalHelper(ptr->right, vars);

    if (ptr->data == "+") return a + b;
    if (ptr->data == "-") return a - b;
    if (ptr->data == "*") return a * b;
    return a / b;
}

#endif