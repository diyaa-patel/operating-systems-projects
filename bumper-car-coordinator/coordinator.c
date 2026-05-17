/**
    @file coordinator.c
    @author Diya Patel
    This program makes a thread safe buffer of car IDs. It implements the coordinator for managing 
    bumper car availability. Rider can obtain a car and return a car and can wake any waiting riders.
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include "coordinator.h"
#include "rider.h"
#include "sleeper.h"

void coordinator_init(Coordinator *c, int numCars) {
    // allocates space for the buffer of car IDs 
    c->capacity = numCars;
    c->buffer = malloc(sizeof(int) * numCars);
    // set all cars to be in the buffer
    c->count = numCars;
    c->in = 0;
    c->out = 0;
    // filling the buffer with IDs, 1 through numCars
    for (int i = 0; i < numCars; i++) {
        c->buffer[i] = i + 1;
    }

    // initalizing the mutex and the condition variables
    pthread_mutex_init(&c->mutex, NULL);
    pthread_cond_init(&c->not_empty, NULL);
}

int getInLine(Coordinator *c, int riderId) {
    pthread_mutex_lock(&c->mutex);

    // waiting until there is a free car
    while (c->count == 0) {
        // if there are no available cars --> wait
        pthread_cond_wait(&c->not_empty, &c->mutex);
    }
    // remove the next car ID from the buffer
    int carId = c->buffer[c->out];
    c->out = (c->out + 1) % c->capacity;
    // decrement count
    c->count--;
    pthread_mutex_unlock(&c->mutex);

    // print out the change in state
    printf("Rider %d got car %d and is now riding.\n", riderId, carId);
    return carId;
}

void returnCar(Coordinator *c, int carId, int riderId) {
    pthread_mutex_lock(&c->mutex);

    // adding the returned car ID at the in position
    c->buffer[c->in] = carId;
    c->in = (c->in + 1) % c->capacity;
    c->count++;

    // waking up one of the riders that are waiting for a car
    pthread_cond_signal(&c->not_empty);
    pthread_mutex_unlock(&c->mutex);

    // printing out the change in state
    printf("Rider %d returned car %d.\n", riderId, carId);
}

void coordinator_destroy(Coordinator *c) {

    // freeing the buffer and destorying the mutex and condition
    free(c->buffer);
    pthread_mutex_destroy(&c->mutex);
    pthread_cond_destroy(&c->not_empty);
}


/**
    This method is a timer thread function that sleeps for the given duration then terminates the program.

    @param arg a pointer to an int that gives the number of seconds to run
 */
static void *timer_thread(void *arg) {
    int seconds = *(int *)arg;
    sleep(seconds);
    printf("Simulation time of %d seconds elapsed. Terminating.\n", seconds);
    exit(EXIT_SUCCESS);
}

/**
    The main entry point of the bumper car simulation.

    @param argc the counter for arguments that should be 4
    @param argv the argument values
    @return 0 if there is a success
*/
int main(int argc, char *argv[]) {

    // checks for the correct number of arguments
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <numCars> <numRiders> <durationSec>\n", argv[0]);
        return 1;
    }

    // initializing the given arguments
    int numCars = atoi(argv[1]);
    int numRiders = atoi(argv[2]);
    int duration = atoi(argv[3]);

    srand(time(NULL));
    Coordinator coord;
    coordinator_init(&coord, numCars);

    // creating the rider threads
    pthread_t *riders = malloc(sizeof(pthread_t) * numRiders);
    RiderArgs *args   = malloc(sizeof(RiderArgs) * numRiders);
    for (int i = 0; i < numRiders; i++) {
        args[i].riderId = i + 1;
        args[i].coord   = &coord;
        pthread_create(&riders[i], NULL, rider_thread, &args[i]);
    }

    // creating the timer thread to end simulation
    pthread_t timer;
    pthread_create(&timer, NULL, timer_thread, &duration);

    // waiting for threads (program will exit in timer_thread)
    for (int i = 0; i < numRiders; i++) {
        pthread_join(riders[i], NULL);
    }
    pthread_join(timer, NULL);

    // destroying buffer and mutex's
    coordinator_destroy(&coord);
    free(riders);
    free(args);
    return EXIT_SUCCESS;
}

