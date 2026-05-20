// Producer-Consumer Problem using Mutex + Condition Variables
// Compile: g++ -pthread 08_producer_consumer_mutex.cpp -o pc_mutex

#include <iostream>
#include <pthread.h>
#include <unistd.h>
using namespace std;

#define BUFFER_SIZE 5
int buffer[BUFFER_SIZE];
int in = 0, out = 0, count = 0;
pthread_mutex_t mutex_lock;
pthread_cond_t not_full, not_empty;

void* producer(void* arg) {
    int id = *(int*)arg;
    for (int i = 0; i < 5; i++) {
        int item = rand() % 100;
        pthread_mutex_lock(&mutex_lock);
        while (count == BUFFER_SIZE)
            pthread_cond_wait(&not_full, &mutex_lock);
        buffer[in] = item;
        cout << "Producer " << id << " produced: " << item << " at slot " << in << "\n";
        in = (in + 1) % BUFFER_SIZE;
        count++;
        pthread_cond_signal(&not_empty);
        pthread_mutex_unlock(&mutex_lock);
        sleep(1);
    }
    return nullptr;
}

void* consumer(void* arg) {
    int id = *(int*)arg;
    for (int i = 0; i < 5; i++) {
        pthread_mutex_lock(&mutex_lock);
        while (count == 0)
            pthread_cond_wait(&not_empty, &mutex_lock);
        int item = buffer[out];
        cout << "Consumer " << id << " consumed: " << item << " from slot " << out << "\n";
        out = (out + 1) % BUFFER_SIZE;
        count--;
        pthread_cond_signal(&not_full);
        pthread_mutex_unlock(&mutex_lock);
        sleep(2);
    }
    return nullptr;
}

int main() {
    pthread_mutex_init(&mutex_lock, nullptr);
    pthread_cond_init(&not_full,  nullptr);
    pthread_cond_init(&not_empty, nullptr);
    pthread_t ptid, ctid;
    int pid = 1, cid = 1;
    pthread_create(&ptid, nullptr, producer, &pid);
    pthread_create(&ctid, nullptr, consumer, &cid);
    pthread_join(ptid, nullptr);
    pthread_join(ctid, nullptr);
    pthread_mutex_destroy(&mutex_lock);
    pthread_cond_destroy(&not_full);
    pthread_cond_destroy(&not_empty);
    return 0;
}
