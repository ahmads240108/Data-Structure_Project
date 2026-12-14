#ifndef LLSTACK_H
#define LLSTACK_H

#include <iostream>
#include <cstdlib>

using namespace std;

template <class StackElement>
class LLStack {
private:
    class Node {
    public:
        StackElement data;
        Node* next;

        Node(StackElement value, Node* link = nullptr)
            : data(value), next(link) {}
    };

    typedef Node* NodePointer;
    NodePointer myTop;

public:
    LLStack();
    LLStack(const LLStack<StackElement>& original);
    ~LLStack();
    const LLStack<StackElement>& operator=(const LLStack<StackElement>& rightHandSide);

    bool empty() const;
    void push(const StackElement& value);
    void display(ostream& out) const;
    StackElement top() const;
    void pop();
    StackElement bottom() const;
    static LLStack<StackElement> intersection(const LLStack<StackElement>& stack1, const LLStack<StackElement>& stack2);
};

// Default constructor
template <class StackElement>
LLStack<StackElement>::LLStack() : myTop(nullptr) {}

// Copy constructor
template <class StackElement>
LLStack<StackElement>::LLStack(const LLStack<StackElement>& original) {
    if (original.myTop == nullptr) {
        myTop = nullptr;
        return;
    }

    myTop = new Node(original.myTop->data);
    NodePointer myPtr = myTop;
    NodePointer origPtr = original.myTop->next;

    while (origPtr != nullptr) {
        myPtr->next = new Node(origPtr->data);
        myPtr = myPtr->next;
        origPtr = origPtr->next;
    }
}

// Destructor
template <class StackElement>
LLStack<StackElement>::~LLStack() {
    NodePointer myPtr = myTop, temp;
    while (myPtr != nullptr) {
        temp = myPtr->next;
        delete myPtr;
        myPtr = temp;
    }
}

// Assignment operator
template <class StackElement>
const LLStack<StackElement>& LLStack<StackElement>::operator=(const LLStack<StackElement>& rightHandSide) {
    if (this != &rightHandSide) {
        this->~LLStack();

        if (rightHandSide.empty()) {
            myTop = nullptr;
        }
        else {
            myTop = new Node(rightHandSide.myTop->data);
            NodePointer myPtr = myTop;
            NodePointer origPtr = rightHandSide.myTop->next;

            while (origPtr != nullptr) {
                myPtr->next = new Node(origPtr->data);
                myPtr = myPtr->next;
                origPtr = origPtr->next;
            }
        }
    }
    return *this;
}

// Check if empty
template <class StackElement>
bool LLStack<StackElement>::empty() const {
    return myTop == nullptr;
}

// Push
template <class StackElement>
void LLStack<StackElement>::push(const StackElement& value) {
    NodePointer newNode = new Node(value);
    newNode->next = myTop;
    myTop = newNode;
}

// Display
template <class StackElement>
void LLStack<StackElement>::display(ostream& out) const {
    if (empty()) {
        cerr << "Stack Empty!\n";
        exit(1);
    }
    for (NodePointer myPtr = myTop; myPtr != nullptr; myPtr = myPtr->next) {
        out << myPtr->data << endl;
    }
}

// Top
template <class StackElement>
StackElement LLStack<StackElement>::top() const {
    if (empty()) {
        cerr << "the stack is empty\n";
        exit(1);
    }
    return myTop->data;
}

// Pop
template <class StackElement>
void LLStack<StackElement>::pop() {
    if (empty()) {
        cerr << "the stack is empty\n";
        return;
    }
    NodePointer temp = myTop;
    myTop = myTop->next;
    delete temp;
}

// Bottom
template <class StackElement>
StackElement LLStack<StackElement>::bottom() const {
    if (empty()) {
        cerr << "the stack is empty\n";
        exit(1);
    }
    NodePointer temp = myTop;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    return temp->data;
}

// Intersection
template <class StackElement>
LLStack<StackElement> LLStack<StackElement>::intersection(const LLStack<StackElement>& stack1, const LLStack<StackElement>& stack2) {
    LLStack<StackElement> stack;

    for (NodePointer s1 = stack1.myTop; s1 != nullptr; s1 = s1->next) {
        for (NodePointer s2 = stack2.myTop; s2 != nullptr; s2 = s2->next) {
            if (s1->data == s2->data) {
                stack.push(s1->data);
                break;
            }
        }
    }
    return stack;
}

#endif