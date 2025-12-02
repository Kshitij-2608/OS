#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <queue>
#include <chrono>
#include <cstdlib>
using namespace std;

/* =========================================================
   ================= PRODUCER–CONSUMER =====================
   ========================================================= */
vector<int> buffer;
const int BUFFER_SIZE = 5;
mutex pc_mtx;
condition_variable pc_not_full, pc_not_empty;

void producer() {
    while (true) {
        int item = rand() % 100 + 1;

        unique_lock<mutex> lock(pc_mtx);
        pc_not_full.wait(lock, [] { return buffer.size() < BUFFER_SIZE; });

        buffer.push_back(item);
        cout << "Produced: " << item << " | Buffer: ";
        for (int x : buffer) cout << x << " ";
        cout << "\n";

        lock.unlock();
        pc_not_empty.notify_one();
        this_thread::sleep_for(chrono::milliseconds(300));
    }
}

void consumer() {
    while (true) {
        unique_lock<mutex> lock(pc_mtx);
        pc_not_empty.wait(lock, [] { return !buffer.empty(); });

        int item = buffer.front();
        buffer.erase(buffer.begin());
        cout << "Consumed: " << item << " | Buffer: ";
        for (int x : buffer) cout << x << " ";
        cout << "\n";

        lock.unlock();
        pc_not_full.notify_one();
        this_thread::sleep_for(chrono::milliseconds(300));
    }
}

void runProducerConsumer() {
    thread t1(producer), t2(consumer);
    t1.join();
    t2.join();
}

/* =========================================================
   ================= DINING PHILOSOPHERS ===================
   ========================================================= */
const int N = 5;
vector<mutex> forks(N);

void philosopher(int id) {
    while (true) {
        cout << "Philosopher " << id << " is thinking...\n";
        this_thread::sleep_for(chrono::milliseconds(700));

        int left = id;
        int right = (id + 1) % N;
        int first = min(left, right);
        int second = max(left, right);

        lock(forks[first], forks[second]);
        lock_guard<mutex> l1(forks[first], adopt_lock);
        lock_guard<mutex> l2(forks[second], adopt_lock);

        cout << "Philosopher " << id << " is eating...\n";
        this_thread::sleep_for(chrono::milliseconds(700));
    }
}

void runDiningPhilosophers() {
    vector<thread> t;
    for (int i = 0; i < N; i++)
        t.emplace_back(philosopher, i);

    for (auto &x : t) x.join();
}

/* =========================================================
   =================== READER–WRITER =======================
   ========================================================= */
int read_count = 0;
mutex rw_mtx;   // protects read_count
mutex rw_lock;  // blocks writers

void reader(int id) {
    while (true) {
        rw_mtx.lock();
        read_count++;
        if (read_count == 1)
            rw_lock.lock();
        rw_mtx.unlock();

        cout << "Reader " << id << " is reading...\n";
        this_thread::sleep_for(chrono::milliseconds(600));

        rw_mtx.lock();
        read_count--;
        if (read_count == 0)
            rw_lock.unlock();
        rw_mtx.unlock();

        this_thread::sleep_for(chrono::milliseconds(600));
    }
}

void writer(int id) {
    while (true) {
        rw_lock.lock();
        cout << "Writer " << id << " is writing...\n";
        this_thread::sleep_for(chrono::milliseconds(1000));
        rw_lock.unlock();

        this_thread::sleep_for(chrono::milliseconds(600));
    }
}

void runReaderWriter() {
    vector<thread> t;
    for (int i = 0; i < 2; i++)
        t.emplace_back(writer, i);
    for (int i = 0; i < 3; i++)
        t.emplace_back(reader, i);

    for (auto &x : t) x.join();
}

/* =========================================================
   =========================== MAIN ========================
   ========================================================= */
int main() {
    srand(time(nullptr));

    cout << "\n1. Producer–Consumer";
    cout << "\n2. Dining Philosophers";
    cout << "\n3. Reader–Writer";
    cout << "\nEnter choice: ";

    int ch;
    cin >> ch;

    switch (ch) {
        case 1: runProducerConsumer(); break;
        case 2: runDiningPhilosophers(); break;
        case 3: runReaderWriter(); break;
        default: cout << "Invalid choice\n";
    }

    return 0;
}
