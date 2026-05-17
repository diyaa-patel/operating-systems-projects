Dining Threads Barrier 

This project implements a barrier synchronization mechanism for threads using 
POSIX pthreads in C++. Four threads simulate "hungry" threads meeting at a restaurnt. 
each thread will wait at a barrier until all threads have arrived, then all proceed to "eat".

Files 
- barrier.cpp: a C++ source file that has all the implementation for the barrier and thread logic. 

Compilation instructions:
1) Use this command on the NCSU unity system: g++ -std=c++11 -pthread barrier.cpp -o barrier 

2) Run the program with: ./barrier  

3) Check if the output is similar to the following: 
I am thread 1, working on Task A, and waiting to eat.
I am thread 2, working on Task B, and waiting to eat.
I am thread 3, working on Task C, and waiting to eat.
I am thread 4, working on Task D, and waiting to eat.
I am thread 4 and I am eating.
I am thread 1 and I am eating.
I am thread 2 and I am eating.
I am thread 3 and I am eating.

Additional Notes: 
- The barrier is implemented by using a pthread_mutex_t and pthread_cond_t 
- When the fourth thread arrives, it will wake all the waiting threads so they can all eat