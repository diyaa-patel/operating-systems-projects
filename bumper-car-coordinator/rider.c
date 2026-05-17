/**
    @file rider.c 
    @author Diya Patel
    This program will hav each rider walk around the park, request a car from the coordinator,
    ride for a givne time, and then return the car.
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "rider.h"
#include "sleeper.h"


void *rider_thread(void *arg) {
    RiderArgs *args = (RiderArgs *)arg;
    int id = args->riderId;
    Coordinator *coord = args->coord;

    while(1) {
        // rider is walking around before requesting a car
        printf("Rider %d is walking around the park.\n", id);
        walkAroundTime();

        // requesting a car and simulating the ride
        int car = getInLine(coord, id);
        rideTime();

        // returning the car after finishing the ride
        returnCar(coord, car, id);
    }
}
