/** 
    @file coordinator .h
    @author Diya Patel

    The header file for coordinator.c
*/

#ifndef COORDINATOR_H
#define COORDINATOR_H

#include <pthread.h>

/**
    The coordinator for managing bumper car availability using a bounded buffer
*/
typedef struct {
    // circular buffer of car IDs 
    int *buffer; 
    // the total number of bumper cars
    int capacity; 
    // the current number of cars in the buffer
    int count; 
    // indinces for enqueue and dequeue
    int in, out;        
    // a mutex that protects the buffer and counters 
    pthread_mutex_t mutex;
    // this mutex is signlaed when a car is returned
    pthread_cond_t not_empty;
} Coordinator;


/**
    This method will initialize the coordinator with car IDs from 1 to numCars in the queue.

    @param c a pointer to the coordinator to initialize
    @param numCars the number of cars and the initial buffer capacity
 */
void coordinator_init(Coordinator *c, int numCars);

/**
    This method will block until a car is available, then remove it from the buffer and return its ID.
    
    @param c a pointer to the coordiator managing the cars.
    @param riderId the id of the rider that is requesting a car
    @return the id of the allocated bumper car
 */
int getInLine(Coordinator *c, int riderId);

/**
    This method will return carId to the buffer, waking one waiting rider if any.
    
    @param c a pointer to the corrdinator that is managing the cars 
    @param carId the ID of the car being returned 
    @param riderID the ID of the rider that is returning the car.
 */
void returnCar(Coordinator *c, int carId, int riderId);

/**
    This mehtod will destroy all synchronization primitives.

    @param c a pointer to the coordinator to destroy.
 */
void coordinator_destroy(Coordinator *c);

#endif
