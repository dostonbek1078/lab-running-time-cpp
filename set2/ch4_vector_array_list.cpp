// Challenge 4 - Space vs Speed: Array, Vector and Pointer-Based Linked List
// Timed:    (i) inserting all n elements, (ii) searching for a value near the end,
//           for std::vector<int>, a raw new int[n] array and a singly linked list.
//           The raw array is allocated before timing (its size is known up front);
//           the vector grows with push_back and the list allocates one Node per insert,
//           because that is how each structure is normally filled.
// Expected: insert O(n) for all three; search O(n) for all three, but the list is slower
//           (nodes are scattered in memory) and uses ~4x more memory per element.
// Compile:  g++ -O0 -std=c++17 -Wall -Wextra ch4_vector_array_list.cpp -o ch4

#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>
using namespace std;
using namespace std::chrono;

const int RUNS = 5;

struct Node {
    int data;
    Node* next;
};

void freeList(Node* head) {
    while (head != nullptr) {
        Node* nxt = head->next;
        delete head;
        head = nxt;
    }
}

int main() {
    const int sizes[] = {100000, 1000000};

    ofstream csv("results/ch4.csv");
    csv << "n,structure,insert_us,search_us,bytes_per_element,total_bytes\n";

    cout << "Challenge 4 - vector vs array vs linked list (average of " << RUNS << " runs, us)\n";
    cout << "sizeof(int) = " << sizeof(int) << " bytes, Node size: " << sizeof(Node) << " bytes\n";

    for (int n : sizes) {
        const int key = n - 2;  // value near the end (element i stores value i)
        long long vIns = 0, vSea = 0, aIns = 0, aSea = 0, lIns = 0, lSea = 0;
        size_t vecCapacity = 0;
        volatile long long found = 0;

        for (int r = 0; r < RUNS; r++) {
            // ---------- (a) std::vector ----------
            auto start = high_resolution_clock::now();
            vector<int> v;
            for (int i = 0; i < n; i++) v.push_back(i);
            auto stop = high_resolution_clock::now();
            vIns += duration_cast<microseconds>(stop - start).count();
            vecCapacity = v.capacity();

            start = high_resolution_clock::now();
            int pos = -1;
            for (int i = 0; i < (int)v.size(); i++)
                if (v[i] == key) { pos = i; break; }
            stop = high_resolution_clock::now();
            vSea += duration_cast<microseconds>(stop - start).count();
            found = found + pos;

            // ---------- (b) raw dynamic array ----------
            int* arr = new int[n];
            start = high_resolution_clock::now();
            for (int i = 0; i < n; i++) arr[i] = i;
            stop = high_resolution_clock::now();
            aIns += duration_cast<microseconds>(stop - start).count();

            start = high_resolution_clock::now();
            pos = -1;
            for (int i = 0; i < n; i++)
                if (arr[i] == key) { pos = i; break; }
            stop = high_resolution_clock::now();
            aSea += duration_cast<microseconds>(stop - start).count();
            found = found + pos;
            delete[] arr;

            // ---------- (c) singly linked list (insert at tail) ----------
            start = high_resolution_clock::now();
            Node* head = nullptr;
            Node* tail = nullptr;
            for (int i = 0; i < n; i++) {
                Node* node = new Node{i, nullptr};
                if (head == nullptr) head = node;
                else tail->next = node;
                tail = node;
            }
            stop = high_resolution_clock::now();
            lIns += duration_cast<microseconds>(stop - start).count();

            start = high_resolution_clock::now();
            pos = -1;
            int idx = 0;
            for (Node* p = head; p != nullptr; p = p->next, idx++)
                if (p->data == key) { pos = idx; break; }
            stop = high_resolution_clock::now();
            lSea += duration_cast<microseconds>(stop - start).count();
            found = found + pos;

            freeList(head);  // delete every node (untimed)
        }

        size_t vecBytes = vecCapacity * sizeof(int);
        size_t arrBytes = n * sizeof(int);
        size_t listBytes = n * sizeof(Node);

        cout << "\nn = " << n << " (searching for value " << key << ")\n";
        cout << setw(14) << "structure" << setw(14) << "insert (us)" << setw(14) << "search (us)"
             << setw(12) << "bytes/elem" << setw(14) << "total bytes\n";
        auto row = [&](const char* name, long long ins, long long sea, double perElem, size_t total) {
            double i = (double)ins / RUNS, s = (double)sea / RUNS;
            cout << fixed << setprecision(1) << setw(14) << name << setw(14) << i << setw(14) << s
                 << setw(12) << setprecision(2) << perElem << setw(13) << total << "\n";
            csv << n << "," << name << "," << fixed << setprecision(1) << i << "," << s << ","
                << setprecision(2) << perElem << "," << total << "\n";
        };
        row("vector", vIns, vSea, (double)vecBytes / n, vecBytes);
        row("array", aIns, aSea, (double)arrBytes / n, arrBytes);
        row("linked_list", lIns, lSea, (double)listBytes / n, listBytes);
        cout << "  vector size = " << n << ", capacity = " << vecCapacity << "\n";
    }
    return 0;
}
