/** 
    @file rider.h
    @author Diya Patel

    The header file for rider.c
*/
#ifndef RIDER_H
#define RIDER_H

#include <pthread.h>
#include "coordinator.h"

/**
    struct with the arguments passed to each rider thread.
 */
typedef struct {
    // the unique ID for the rider
    int riderId;        
    // the shared coordinator instance
    Coordinator *coord;
} RiderArgs;

 
/**
    This method takes the rider thread and loops through the methods

    @param arg a pointer to a RiderArgs struct.
 */
void *rider_thread(void *arg);

#endif
