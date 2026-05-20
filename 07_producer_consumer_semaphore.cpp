// Producer-Consumer Problem using Semaphore
// Compile: g++ -pthread 07_producer_consumer_semaphore.cpp -o pc_sem

#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
using namespace std;

#define BUFFER_SIZE 5
int buffer[BUFFER_SIZE];
int in = 0, out = 0;
sem_t empty_sem, full_sem, mutex_sem;

void* producer(void* arg) {
    int id = *(int*)arg;
    for (int i = 0; i < 5; i++) {
        int item = rand() % 100;
        sem_wait(&empty_sem);
        sem_wait(&mutex_sem);
        buffer[in] = item;
        cout << "Producer " << id << " produced: " << item << " at slot " << in << "\n";
        in = (in + 1) % BUFFER_SIZE;
        sem_post(&mutex_sem);
        sem_post(&full_sem);
        sleep(1);
    }
    return nullptr;
}

void* consumer(void* arg) {
    int id = *(int*)arg;
    for (int i = 0; i < 5; i++) {
        sem_wait(&full_sem);
        sem_wait(&mutex_sem);
        int item = buffer[out];
        cout << "Consumer " << id << " consumed: " << item << " from slot " << out << "\n";
        out = (out + 1) % BUFFER_SIZE;
        sem_post(&mutex_sem);
        sem_post(&empty_sem);
        sleep(2);
    }
    return nullptr;
}

int main() {
    sem_init(&empty_sem, 0, BUFFER_SIZE);
    sem_init(&full_sem,  0, 0);
    sem_init(&mutex_sem, 0, 1);
    pthread_t ptid, ctid;
    int pid = 1, cid = 1;
    pthread_create(&ptid, nullptr, producer, &pid);
    pthread_create(&ctid, nullptr, consumer, &cid);
    pthread_join(ptid, nullptr);
    pthread_join(ctid, nullptr);
    sem_destroy(&empty_sem);
    sem_destroy(&full_sem);
    sem_destroy(&mutex_sem);
    return 0;
}
