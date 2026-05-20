// Dining Philosopher Problem using Semaphore
// Compile: g++ -pthread 09_dining_philosopher_semaphore.cpp -o dining_sem

#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
using namespace std;

#define N 5
sem_t fork_sem[N];

void* philosopher(void* arg) {
    int id = *(int*)arg;
    int left  = id;
    int right = (id + 1) % N;

    for (int i = 0; i < 3; i++) {
        cout << "Philosopher " << id << " is thinking\n";
        sleep(rand() % 3 + 1);

        // Pick up forks (lower index first to avoid deadlock)
        if (left < right) {
            sem_wait(&fork_sem[left]);
            sem_wait(&fork_sem[right]);
        } else {
            sem_wait(&fork_sem[right]);
            sem_wait(&fork_sem[left]);
        }

        cout << "Philosopher " << id << " is eating\n";
        sleep(rand() % 2 + 1);

        sem_post(&fork_sem[left]);
        sem_post(&fork_sem[right]);
        cout << "Philosopher " << id << " finished eating\n";
    }
    return nullptr;
}

int main() {
    pthread_t tid[N];
    int ids[N];
    for (int i = 0; i < N; i++) sem_init(&fork_sem[i], 0, 1);
    for (int i = 0; i < N; i++) { ids[i] = i; pthread_create(&tid[i], nullptr, philosopher, &ids[i]); }
    for (int i = 0; i < N; i++) pthread_join(tid[i], nullptr);
    for (int i = 0; i < N; i++) sem_destroy(&fork_sem[i]);
    return 0;
}
