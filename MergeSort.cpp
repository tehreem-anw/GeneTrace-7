#include "MergeSort.h"

// Merge Sort: TC: O (n log n)

void MergeSort::sortRecords(SampleRecord records[], int count){     // starts the sorting process
    if (records == nullptr || count <= 1){
        return;
    }

    SampleRecord* temp = new SampleRecord[count];
    mergeSortRecursive(records, temp, 0, count - 1);
    delete[] temp;
}

void MergeSort::mergeSortRecursive(SampleRecord records[], SampleRecord temp[], int left, int right){
    if (left >= right){
        return;
    }

    int mid = left + (right - left) / 2;

    mergeSortRecursive(records, temp, left, mid);

    mergeSortRecursive(records, temp, mid + 1, right);

    merge(records, temp, left, mid, right);
}

void MergeSort::merge(SampleRecord records[], SampleRecord temp[], int left, int mid, int right){
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right){
        if (records[i].sampleID <= records[j].sampleID){
            temp[k] = records[i];
            i++;
        }
        else{
            temp[k] = records[j];
            j++;
        }
        k++;
    }

    while (i <= mid){
        temp[k] = records[i];
        i++;
        k++;
    }

    while (j <= right){
        temp[k] = records[j];
        j++;
        k++;
    }

    for (int x = left; x <= right; x++){
        records[x] = temp[x];
    }
}

void MergeSort::displayRecords(const SampleRecord records[], int count) const{
    if (count == 0){
        cout << "No sample records available." << endl;
        return;
    }

    cout << "\nSample Records:\n" << endl;

    for (int i = 0; i < count; i++){
        cout << "Sample ID: " << records[i].sampleID << endl;
        cout << "City: " << records[i].city << endl;
        cout << "Date: " << records[i].date << endl;
        cout << "Hospital: " << records[i].hospital << endl;

        cout << "-----------------------------" << endl;
    }
}

