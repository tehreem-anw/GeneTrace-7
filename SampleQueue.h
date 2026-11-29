#pragma once

#include <iostream>
#include <string>

using namespace std;

struct QueueNode{
    string sampleID;
    QueueNode* next;

    QueueNode(string id){
        sampleID = id;
        next = nullptr;
    }
};

class SampleQueue{
    QueueNode* front;
    QueueNode* rear;

public:
    SampleQueue();

    ~SampleQueue();

    void enqueue(const string& sampleID);

    string dequeue();

    bool isEmpty() const;
};

