#include "SearchHistory.h"

SearchHistory::SearchHistory(){
    top = nullptr;
}


void SearchHistory::push(const string& operation){
    StackNode* newNode = new StackNode(operation);
    newNode->next = top;
    top = newNode;
}

string SearchHistory::pop(){
    if (top == nullptr){
        return "";
    }

    StackNode* temp = top;
    string operation = temp->operation;
    top = top->next;
    delete temp;

    return operation;
}

string SearchHistory::peek() const{
    if (top == nullptr){
        return "";
    }

    return top->operation;
}

bool SearchHistory::isEmpty() const{
    return top == nullptr;
}


void SearchHistory::display() const{
    if (top == nullptr){
        cout << "No search history available." << endl;
        return;
    }

    StackNode* curr = top;
    int count = 1;

    cout << "\nRecent Search History:\n" << endl;

    while (curr != nullptr){
        cout << count << ". " << curr->operation << endl;
        curr = curr->next;
        count++;
    }
}

SearchHistory::~SearchHistory(){
    while (top != nullptr){
        StackNode* temp = top;
        top = top->next;
        delete temp;
    }
}
