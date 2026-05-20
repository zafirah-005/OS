// Reader-Writer Problem using Mutex (pthread)
// Compile: g++ -pthread 05_reader_writer_mutex.cpp -o rw_mutex

#include <iostream>
#include <pthread.h>
#include <unistd.h>
using namespace std;

pthread_mutex_t mutex_lock;
pthread_mutex_t write_lock;
int reader_count = 0;
int shared_data  = 0;

void* reader(void* arg) {
    int id = *(int*)arg;
    pthread_mutex_lock(&mutex_lock);
    reader_count++;
    if (reader_count == 1)
        pthread_mutex_lock(&write_lock); // first reader blocks writer
    pthread_mutex_unlock(&mutex_lock);

    // --- reading section ---
    cout << "Reader " << id << " reads: " << shared_data << "\n";
    sleep(1);

    pthread_mutex_lock(&mutex_lock);
    reader_count--;
    if (reader_count == 0)
        pthread_mutex_unlock(&write_lock); // last reader releases writer
    pthread_mutex_unlock(&mutex_lock);
    return nullptr;
}

void* writer(void* arg) {
    int id = *(int*)arg;
    pthread_mutex_lock(&write_lock);

    // --- writing section ---
    shared_data += 10;
    cout << "Writer " << id << " writes: " << shared_data << "\n";
    sleep(1);

    pthread_mutex_unlock(&write_lock);
    return nullptr;
}

int main() {
    pthread_mutex_init(&mutex_lock, nullptr);
    pthread_mutex_init(&write_lock, nullptr);

    const int NR = 3, NW = 2;
    pthread_t rtid[NR], wtid[NW];
    int rid[NR], wid[NW];

    for (int i = 0; i < NR; i++) { rid[i] = i+1; pthread_create(&rtid[i], nullptr, reader, &rid[i]); }
    for (int i = 0; i < NW; i++) { wid[i] = i+1; pthread_create(&wtid[i], nullptr, writer, &wid[i]); }

    for (int i = 0; i < NR; i++) pthread_join(rtid[i], nullptr);
    for (int i = 0; i < NW; i++) pthread_join(wtid[i], nullptr);

    pthread_mutex_destroy(&mutex_lock);
    pthread_mutex_destroy(&write_lock);
    return 0;
}
