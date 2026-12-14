// ================= PERSON 1 =================
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <unordered_map>
#include "LLStack.h"
#include "ExprTree.h"

using namespace std;

bool isOp(string s) {
    return s == "+" || s == "-" || s == "*" || s == "/";
}

int prec(string op) {
    if (op == "*" || op == "/") return 2;
    if (op == "+" || op == "-") return 1;
    return 0;
}

// 1. INFIX -> POSTFIX (LLStack)
vector<string> infixToPostfix(vector<string> tokens) {
    vector<string> res;
    LLStack<string> st;

    for (string t : tokens) {
        if (t == "(") {
            st.push(t);
        }
        else if (t == ")") {
            while (!st.empty() && st.top() != "(") {
                res.push_back(st.top());
                st.pop();
            }
            st.pop(); // remove '('
        }
        else if (isOp(t)) {
            while (!st.empty() && prec(st.top()) >= prec(t)) {
                res.push_back(st.top());
                st.pop();
            }
            st.push(t);
        }
        else {
            res.push_back(t); // number or variable
        }
    }
    while (!st.empty()) {
        res.push_back(st.top());
        st.pop();
    }
    return res;
}

// ================= PERSON 2 =================
// 2. INFIX -> PREFIX (LLStack)
vector<string> infixToPrefix(vector<string> tokens) {
    reverse(tokens.begin(), tokens.end());
    for (string& t : tokens) {
        if (t == "(") t = ")";
        else if (t == ")") t = "(";
    }
    vector<string> res = infixToPostfix(tokens);
    reverse(res.begin(), res.end());
    return res;
}

// 3. POSTFIX -> INFIX (LLStack)
string postfixToInfix(vector<string> tokens) {
    LLStack<string> st;
    for (string t : tokens) {
        if (isOp(t)) {
            string b = st.top(); st.pop();
            string a = st.top(); st.pop();
            st.push("( " + a + " " + t + " " + b + " )");
        }
        else {
            st.push(t);
        }
    }
    return st.top();
}

// ================= PERSON 3 =================
// 4. PREFIX -> POSTFIX (LLStack)
vector<string> prefixToPostfix(vector<string> tokens) {
    LLStack<vector<string>> st;
    for (int i = tokens.size() - 1; i >= 0; i--) {
        if (isOp(tokens[i])) {
            vector<string> a = st.top(); st.pop();
            vector<string> b = st.top(); st.pop();
            a.insert(a.end(), b.begin(), b.end());
            a.push_back(tokens[i]);
            st.push(a);
        }
        else {
            st.push({ tokens[i] });
        }
    }
    return st.top();
}

// ================= PERSON 4 =================
// 5 & 6. BUILD & EVALUATE BINARY TREE (Handled by ExprTree<string> in ExprTree.h)

// ================= PERSON 5 =================
// 7. EVALUATE POSTFIX USING LLSTACK
int evalStack(vector<string> postfix, unordered_map<string, int>& vars) {
    LLStack<int> st;
    for (string t : postfix) {
        if (isOp(t)) {
            int b = st.top(); st.pop();
            int a = st.top(); st.pop();
            if (t == "+") st.push(a + b);
            else if (t == "-") st.push(a - b);
            else if (t == "*") st.push(a * b);
            else if (t == "/") st.push(a / b);
        }
        else {
            if (isalpha(t[0])) st.push(vars[t]);
            else st.push(stoi(t));
        }
    }
    return st.top();
}

int main() {
    int type;
    cout << "1. Infix | 2. Postfix | 3. Prefix\nChoose format: ";
    cin >> type;
    cin.ignore();

    string line;
    cout << "Enter space-separated expression (e.g. ( 10 + x ) * 2 ): ";
    getline(cin, line);

    stringstream ss(line);
    string token;
    vector<string> tokens;
    while (ss >> token) tokens.push_back(token);

    // ================= PERSON 6 =================
    vector<string> postfix, prefix;
    string infix;

    if (type == 1) {
        infix = line;
        postfix = infixToPostfix(tokens);
        prefix = infixToPrefix(tokens);
    }
    else if (type == 2) {
        postfix = tokens;
        infix = postfixToInfix(postfix);
        stringstream ss2(infix);
        vector<string> infTokens;
        while (ss2 >> token) infTokens.push_back(token);
        prefix = infixToPrefix(infTokens);
    }
    else {
        prefix = tokens;
        postfix = prefixToPostfix(prefix);
        infix = postfixToInfix(postfix);
    }

    cout << "\nInfix:   " << infix << endl;
    cout << "Prefix:  "; for (string s : prefix) cout << s << " "; cout << endl;
    cout << "Postfix: "; for (string s : postfix) cout << s << " "; cout << endl;

    unordered_map<string, int> vars;
    for (string t : postfix) {
        if (isalpha(t[0]) && vars.find(t) == vars.end()) {
            cout << "Enter value for " << t << ": ";
            cin >> vars[t];
        }
    }

    // Build tree and evaluate using ExprTree<string>
    ExprTree<string> tree;
    tree.buildFromPostfix(postfix);

    cout << "\nResult (Stack): " << evalStack(postfix, vars) << endl;
    cout << "Result (Tree):  " << tree.evalTree(vars) << endl;

    return 0;
}