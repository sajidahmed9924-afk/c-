#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
using namespace std;

queue<int> buffer;              // shared buffer
const unsigned int MAX_SIZE = 5; // buffer size limit

mutex mtx;
condition_variable cv;

void producer(int id) {
    for (int i = 1; i <= 10; i++) {
        unique_lock<mutex> lock(mtx);
        cv.wait(lock, [] { return buffer.size() < MAX_SIZE; }); // wait if buffer full

        buffer.push(i);
        cout << "Producer " << id << " produced " << i << endl;

        cv.notify_all(); // notify consumer
    }
}

void consumer(int id) {
    for (int i = 1; i <= 10; i++) {
        unique_lock<mutex> lock(mtx);
        cv.wait(lock, [] { return !buffer.empty(); }); // wait if buffer empty

        int item = buffer.front();
        buffer.pop();
        cout << "Consumer " << id << " consumed " << item << endl;

        cv.notify_all(); // notify producer
    }
}

int main() {
    thread t1(producer, 1);
    thread t2(consumer, 1);

    t1.join();
    t2.join();

    return 0;
}

