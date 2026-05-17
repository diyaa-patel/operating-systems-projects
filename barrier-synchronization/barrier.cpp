/**
    @file barrier.cpp
    @author Diya Patel 
    This program will simulate the dining threads where four hungry threads meet at a restaurant to eat.
*/

#include <iostream>
#include <pthread.h>

/** the number of threads that are participating in the barrier */
const int NUM_THREADS = 4;
/** a counter for the number of threads that have arrived at the barrier */
int countArrived = 0;
/** a mutex to protect the counter and condition */ 
pthread_mutex_t mutex;
/** the condition variable for barrier synchronization */ 
pthread_cond_t cond;

// Barrier function: blocks threads until NUM_THREADS have called it

/** 
    This method will block the calling thread until the required number of threads have arrived. 
    It will increment the arrival counter under mutex protextion. If not all threads have arrived, 
    waits on the condition varibale. The last arriving thread broadcasts to wake all waiting threads.
*/
void barrier() {
    // aquiring the mutex before updating the shared counter.
    pthread_mutex_lock(&mutex);
    countArrived++;
    if (countArrived < NUM_THREADS) {
        // If not all threads have arrived, wait for the broadcasts
        pthread_cond_wait(&cond, &mutex);
    } 
    else {
        // when the last thread arrives wake all the waiting threads
        pthread_cond_broadcast(&cond);
    }
    // releases the mutex after updating or waiting
    pthread_mutex_unlock(&mutex);
}

/**
    This method is the thread entry function which announces hte arrival, waits at the barrier, and announces the eating.

    @param arg a pointer to an integer that represents the thread ID
*/
void* threadFunc(void* arg) {
    // makes the pointer into an int
    int id = *reinterpret_cast<int*>(arg);
    char task = 'A' + (id - 1);
    // printing the wait message before the barrier
    std::cout << "I am thread " << id << ", working on Task " << task << ", and waiting to eat." << std::endl;

    barrier();
    
    // after the barrier it prints the eating message
    std::cout << "I am thread " << id << " and I am eating." << std::endl;
    return nullptr;
}

/**
    The Entry point of the program. 
    @return 0 if exited sucessfully
*/
int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    // initializes synchronization primitives
    pthread_mutex_init(&mutex, nullptr);
    pthread_cond_init(&cond, nullptr);

    // creating threads
    for (int i = 0; i < NUM_THREADS; ++i) {
        ids[i] = i + 1;
        pthread_create(&threads[i], nullptr, threadFunc, &ids[i]);
    }

    // wating for all threads to finish
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], nullptr);
    }

    // cleaning up the mutex and the condition
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}
