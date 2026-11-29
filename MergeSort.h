#pragma once

#include <iostream>
#include <string>

using namespace std;

struct SampleRecord{
    string sampleID;
    string city;
    string date;
    string hospital;
};

class MergeSort{
    void mergeSortRecursive(SampleRecord records[], SampleRecord temp[], int left, int right);

    void merge(SampleRecord records[], SampleRecord temp[], int left, int mid, int right);

public:
    void sortRecords(SampleRecord records[], int count);

    void displayRecords(const SampleRecord records[], int count) const;
};
