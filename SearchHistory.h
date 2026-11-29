#pragma once

#include <iostream>
#include <string>

using namespace std;

struct StackNode{
    string operation;
    StackNode* next;

    StackNode(string op){
        operation = op;
        next = nullptr;
    }
};

class SearchHistory{
    StackNode* top;

public:
    SearchHistory();

    ~SearchHistory();

    void push(const string& operation);

    string pop();

    string peek() const;

    bool isEmpty() const;

    void display() const;
};

