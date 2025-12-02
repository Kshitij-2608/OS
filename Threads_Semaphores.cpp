#include <iostream>
#include <thread>
#include <vector>
#include <semaphore>
#include <chrono>
#include <cstdlib>

using namespace std;

vector<int> buffer;
const int BUFFER_SIZE = 5;

// Semaphores
counting_semaphore<5> empty(BUFFER_SIZE);  // same as empty = threading.Semaphore(5)
counting_semaphore<5> full(0);             // same as full = threading.Semaphore(0)
binary_semaphore mutex(1);                 // same as mutex = threading.Semaphore(1)

void producer() {
    while (true) {
        int item = rand() % 100 + 1;

        empty.acquire();   // wait if buffer full
        mutex.acquire();   // enter critical section

        buffer.push_back(item);
        cout << "Produced: " << item << " | Buffer: ";
        for (int x : buffer) cout << x << " ";
        cout << "\n";

        mutex.release();   // exit critical section
        full.release();    // signal item available

        this_thread::sleep_for(chrono::milliseconds(300));
    }
}

void consumer() {
    while (true) {
        full.acquire();    // wait if buffer empty
        mutex.acquire();   // enter critical section

        int item = buffer.front();
        buffer.erase(buffer.begin());
        cout << "Consumed: " << item << " | Buffer: ";
        for (int x : buffer) cout << x << " ";
        cout << "\n";

        mutex.release();   // exit critical section
        empty.release();   // signal space available

        this_thread::sleep_for(chrono::milliseconds(300));
    }
}

int main() {
    srand(time(nullptr));

    thread t1(producer);
    thread t2(consumer);

    t1.join();
    t2.join();

    return 0;
}
