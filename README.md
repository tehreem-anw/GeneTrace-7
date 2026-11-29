# 🧬 GeneTrace-7
*DNA Sequence & Sample Information Tracker*

---

### 🎯 Objective

GeneTrace-7 is a C++ based application developed to demonstrate the practical implementation of Data Structures and Algorithms through DNA sequence searching and sample information management.

The system allows users to search DNA patterns, identify matching variants, retrieve sample records, maintain search history, process multiple sample IDs, and sort sample information using custom-built data structures and algorithms.

### 🔬 Key Features

**DNA Mutation Searching (KMP):** Uses the Knuth-Morris-Pratt algorithm to find all occurrences of a specific DNA pattern within a genomic sequence.

**Variant Prefix Searching (Trie):** Stores DNA variant codes in a custom Prefix Tree and retrieves matching variants based on user-entered prefixes.

**Sample Metadata Lookup (Hash Table):** Provides sample information using unique sample IDs, with collision resolution through Separate Chaining.

**Recent Search History (Stack):** Maintains a history of recent operations using the Last-In, First-Out (LIFO) principle.

**Batch Sample Lookup (Queue):** Processes multiple sample IDs in their entered order using the First-In, First-Out (FIFO) principle.

**Sample Record Sorting (Merge Sort):** Sorts complete sample records in ascending order based on their sample IDs.

**File Handling:** Loads genomic sequences, variant codes, and sample metadata from external TXT and CSV files.

### 💻 Technical Architecture

The project is implemented using custom-built data structures and algorithms:

- **String Matching:** KMP algorithm with LPS preprocessing.
- **Tree Structures:** Trie with four child pointers representing A, C, G, and T.
- **Hashing:** Custom Hash Table with Separate Chaining using Linked Lists.
- **Stack & Queue:** Linked-list-based implementations.
- **Sorting:** Merge Sort using Divide and Conquer and dynamic temporary arrays.
- **Memory Management:** Pointers, dynamic memory allocation, and destructors.
- **Recursion:** Used in Trie traversal and Merge Sort.

### 🛠️ Built With

- **Language:** C++
- **Compiler:** GCC / MinGW
- **IDE:** Visual Studio Code
- **Libraries:** iostream, string, fstream, sstream, cctype
- **Version Control:** Git & GitHub

### 📂 Input Files

- `genome.txt` — Genomic DNA sequence.
- `variants.csv` — DNA variant codes and names.
- `metadata.csv` — Sample IDs and associated information.

### ▶️ Compilation & Execution

Compile using GCC:

```bash
g++ -std=c++11 main.cpp FileHandler.cpp StringSearch.cpp VariantTrie.cpp MetadataHashTable.cpp SearchHistory.cpp SampleQueue.cpp MergeSort.cpp -o GeneTraceDSA.exe
```

Run on Windows:

```bash
.\GeneTraceDSA.exe
```
### 💻 Console
<img width="323" height="228" alt="image" src="https://github.com/user-attachments/assets/e1182a7c-7bd9-4c20-81a6-f3c81bcc812a" />

---

*Developed as an individual Data Structures and Algorithms project at FAST-NUCES, Karachi Campus.*
