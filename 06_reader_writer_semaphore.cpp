// Reader-Writer Problem using Semaphore
// Compile: g++ -pthread 06_reader_writer_semaphore.cpp -o rw_sem

#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
using namespace std;

sem_t mutex_sem, write_sem;
int reader_count = 0, shared_data = 0;

void* reader(void* arg) {
    int id = *(int*)arg;
    sem_wait(&mutex_sem);
    reader_count++;
    if (reader_count == 1) sem_wait(&write_sem);
    sem_post(&mutex_sem);

    cout << "Reader " << id << " reads: " << shared_data << "\n";
    sleep(1);

    sem_wait(&mutex_sem);
    reader_count--;
    if (reader_count == 0) sem_post(&write_sem);
    sem_post(&mutex_sem);
    return nullptr;
}

void* writer(void* arg) {
    int id = *(int*)arg;
    sem_wait(&write_sem);
    shared_data += 10;
    cout << "Writer " << id << " writes: " << shared_data << "\n";
    sleep(1);
    sem_post(&write_sem);
    return nullptr;
}

int main() {
    sem_init(&mutex_sem, 0, 1);
    sem_init(&write_sem, 0, 1);
    const int NR = 3, NW = 2;
    pthread_t rtid[NR], wtid[NW];
    int rid[NR], wid[NW];
    for (int i = 0; i < NR; i++) { rid[i] = i+1; pthread_create(&rtid[i], nullptr, reader, &rid[i]); }
    for (int i = 0; i < NW; i++) { wid[i] = i+1; pthread_create(&wtid[i], nullptr, writer, &wid[i]); }
    for (int i = 0; i < NR; i++) pthread_join(rtid[i], nullptr);
    for (int i = 0; i < NW; i++) pthread_join(wtid[i], nullptr);
    sem_destroy(&mutex_sem);
    sem_destroy(&write_sem);
    return 0;
}
