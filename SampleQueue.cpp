#include "SampleQueue.h"

SampleQueue::SampleQueue(){
    front = nullptr;
    rear = nullptr;
}

void SampleQueue::enqueue(const string& sampleID){
    if (sampleID.empty()){
        return;
    }

    QueueNode* newNode = new QueueNode(sampleID);

    if (front == nullptr){
        front = newNode;
        rear = newNode;
    }
    else{
        rear->next = newNode;
        rear = newNode;
    }
}

string SampleQueue::dequeue(){
    if (front == nullptr){
        return "";
    }

    QueueNode* temp = front;
    string id = temp->sampleID;
    front = front->next;

    if (front == nullptr){
        rear = nullptr;
    }
    delete temp;

    return id;
}

bool SampleQueue::isEmpty() const{
    return front == nullptr;
}

SampleQueue::~SampleQueue(){
    while (front != nullptr){
        QueueNode* temp = front;
        front = front->next;
        delete temp;
    }
    rear = nullptr;
}
