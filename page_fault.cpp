#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

/* ---------------- FIFO ---------------- */
int fifo(const vector<int>& pages, int capacity) {
    vector<int> frame(capacity, -1);
    int faults = 0, index = 0;

    for (int page : pages) {
        bool found = false;
        for (int f : frame) {
            if (f == page) {
                found = true;
                break;
            }
        }

        if (!found) {
            frame[index] = page;
            index = (index + 1) % capacity;
            faults++;
        }
    }
    return faults;
}

/* ---------------- LRU ---------------- */
int lru(const vector<int>& pages, int capacity) {
    vector<int> frame;
    int faults = 0;

    for (int page : pages) {
        auto it = find(frame.begin(), frame.end(), page);

        if (it == frame.end()) {  // page fault
            if (frame.size() == capacity)
                frame.erase(frame.begin()); // remove least recently used

            frame.push_back(page);
            faults++;
        } else {
            frame.erase(it);     // move page to most recent
            frame.push_back(page);
        }
    }
    return faults;
}

/* ---------------- Optimal ---------------- */
int optimal(const vector<int>& pages, int capacity) {
    vector<int> frame;
    int faults = 0, n = pages.size();

    for (int i = 0; i < n; i++) {
        int page = pages[i];

        if (find(frame.begin(), frame.end(), page) == frame.end()) {
            if (frame.size() == capacity) {
                int farthest = -1, replaceIndex = -1;

                for (int j = 0; j < frame.size(); j++) {
                    int k;
                    for (k = i + 1; k < n; k++) {
                        if (frame[j] == pages[k])
                            break;
                    }
                    if (k > farthest) {
                        farthest = k;
                        replaceIndex = j;
                    }
                }
                frame[replaceIndex] = page;
            } else {
                frame.push_back(page);
            }
            faults++;
        }
    }
    return faults;
}

int main() {
    int n;
    cout << "Enter number of pages in reference string: ";
    cin >> n;

    vector<int> pages(n);
    cout << "Enter the reference string:\n";
    for (int i = 0; i < n; i++)
        cin >> pages[i];

    int capacity;
    cout << "Enter number of frames: ";
    cin >> capacity;

    cout << "\nFIFO Page Faults: " << fifo(pages, capacity) << endl;
    cout << "LRU Page Faults: " << lru(pages, capacity) << endl;
    cout << "Optimal Page Faults: " << optimal(pages, capacity) << endl;

    return 0;
}
