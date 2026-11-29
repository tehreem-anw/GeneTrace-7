#include <iostream>
#include <string>
#include <cctype>

#include "FileHandler.h"
#include "StringSearch.h"
#include "VariantTrie.h"
#include "MetadataHashTable.h"
#include "SearchHistory.h"
#include "SampleQueue.h"
#include "MergeSort.h"

using namespace std;


// Checks and converts user-entered DNA patterns

bool checkDNAInput(string& dna){
    if (dna.empty()){
        return false;
    }

    for (int i = 0; i < (int)dna.length(); i++){
        dna[i] = toupper(dna[i]);

        if (dna[i] != 'A' && dna[i] != 'C' &&
            dna[i] != 'G' && dna[i] != 'T'){
            return false;
        }
    }

    return true;
}


int main(){
    FileHandler fileHandler;
    StringSearch search;
    VariantTrie trie;
    MetadataHashTable table;
    SearchHistory history;
    SampleQueue sampleQueue;
    MergeSort sorter;

    string genome;

    SampleRecord* records = nullptr;

    int recordCount = 0;
    int capacity = 0;

    // Load all 3 files
    cout << "\nLoading GeneTrace Database...\n" << endl;

    if (!fileHandler.loadGenomeFile("genome.txt", genome)){
        delete[] records;
        return 1;
    }

    cout << endl;

    if (!fileHandler.loadVariantsFile("variants.csv", trie)){
        delete[] records;
        return 1;
    }

    cout << endl;

    if (!fileHandler.loadMetadataFile("metadata.csv", table, records, recordCount, capacity)){
        delete[] records;
        return 1;
    }

    cout << "\n========================================" << endl;
    cout << "       ALL FILES LOADED SUCCESSFULLY" << endl;
    cout << "========================================" << endl;

    // Main menu

    int choice;

    do
    {
        cout << "\n========================================" << endl;
        cout << "              GENETRACE-7" << endl;
        cout << "       DNA SEQUENCE & SAMPLE TRACKER" << endl;
        cout << "========================================" << endl;

        cout << "[1] Search DNA Mutation (KMP)" << endl;
        cout << "[2] Search DNA Variants (Trie)" << endl;
        cout << "[3] Look Up Sample Information (Hash Table)" << endl;
        cout << "[4] View Recent Search History (Stack)" << endl;
        cout << "[5] Batch Sample Lookup (Queue)" << endl;
        cout << "[6] Sort Sample Records (Merge Sort)" << endl;
        cout << "[7] Exit" << endl;

        cout << "\nEnter your choice: ";
        
        if (!(cin >> choice)){
            cin.clear();
            cin.ignore(10000, '\n');

            cout << "Invalid input. Enter a number." << endl;
            continue;
        }

        switch (choice){

            // OPTION 1: KMP SEARCH
            case 1:{
                string pattern;

                cout << "\nEnter DNA pattern: ";
                cin >> pattern;

                if (!checkDNAInput(pattern)){
                    cout << "Invalid DNA pattern." << endl;
                    break;
                }

                int matchCount = 0;

                int* matches = search.KMP_Search(genome, pattern, matchCount);

                if (matches == nullptr){
                    cout << "Pattern is longer than the genome." << endl;
                }
                else if (matchCount == 0){
                    cout << "No matches found." << endl;
                }
                else{
                    cout << "\nPattern found at positions:" << endl;

                    for (int i = 0; i < matchCount; i++)
                    {
                        cout << matches[i] << endl;
                    }

                    cout << "\nTotal matches: " << matchCount << endl;
                }

                delete[] matches;

                history.push("KMP Search: " + pattern);

                break;
            }

            // OPTION 2: TRIE SEARCH
            case 2:{
                string prefix;

                cout << "\nEnter DNA prefix: ";
                cin >> prefix;

                VariantResultNode* results = trie.searchPrefix(prefix);

                if (results == nullptr){
                    cout << "No matching variants found." << endl;
                }
                else{
                    cout << "\nMatching Variants:\n" << endl;

                    VariantResultNode* curr = results;

                    while (curr != nullptr)
                    {
                        cout << curr->variantName << endl;

                        curr = curr->next;
                    }
                }

                if (results != nullptr){
                    trie.deleteResults(results);
                }

                history.push("Trie Search: " + prefix);

                break;
            }

            // OPTION 3: HASH TABLE LOOKUP
            case 3:{
                string sampleID;

                cout << "\nEnter Sample ID: ";
                cin >> sampleID;

                string result = table.searchMetadata(sampleID);

                if (result == ""){
                    cout << "Sample not found." << endl;
                }
                else{
                    cout << "\nSample Information:" << endl;
                    cout << result << endl;
                }

                history.push("Sample Lookup: " + sampleID);

                break;
            }

            // OPTION 4: STACK HISTORY
            case 4:{
                history.display();
                break;
            }

            // OPTION 5: QUEUE BATCH LOOKUP
            case 5:{
                int total;

                cout << "\nHow many sample IDs do you want to search? ";
                cin >> total;

                if (total <= 0){
                    cout << "Invalid number of sample IDs." << endl;
                    break;
                }

                string sampleID;

                for (int i = 0; i < total; i++){
                    cout << "Enter Sample ID " << i + 1 << ": ";
                    cin >> sampleID;

                    sampleQueue.enqueue(sampleID);
                }


                cout << "\nProcessing Sample IDs...\n" << endl;

                while (!sampleQueue.isEmpty()){
                    string id = sampleQueue.dequeue();

                    string result = table.searchMetadata(id);

                    cout << "\nSample ID: " << id << endl;

                    if (result == ""){
                        cout << "Sample not found." << endl;
                    }
                    else{
                        cout << "Information: " << result << endl;
                    }

                    history.push("Batch Lookup: " + id);
                }

                break;
            }

            // OPTION 6: MERGE SORT
            case 6:{
                if (recordCount == 0){
                    cout << "No sample records available." << endl;
                    break;
                }

                cout << "\nSorting sample records..." << endl;
                sorter.sortRecords(records, recordCount);

                cout << "\nRecords sorted successfully!" << endl;
                sorter.displayRecords(records, recordCount);

                history.push("Merge Sort: Sample Records");

                break;
            }

            // OPTION 7: EXIT

            case 7:{
                cout << "\nExiting GeneTrace-7..." << endl;

                break;
            }

            default:{
                cout << "Invalid menu choice. Try again." << endl;
            }

        }

    } while (choice != 7);


    // Release dynammic memory
    delete[] records;

    return 0;
}

