/** 
  @file name.c
  @author Diya Patel 
  Demonstrates creating and synchronizing processes in Unix using fork() and wait().
  The child process prints the last name, and the parent process prints the first name.
 */

#include <stdio.h>      
#include <unistd.h>     
#include <sys/types.h>  
#include <sys/wait.h> 
#include <stdlib.h>    

/**
    The main method that will executed and print out my last name then my first name
    @return 0 if exits sucessfully s
*/
int main() {
    pid_t pid;

    // Create a new process using fork() system call
    pid = fork();

    // check if fork() failed, prints error message and exits 
    if (pid < 0) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    // only runs in child when pid is 0 
    if (pid == 0) {
        // prints the last name with a comma and space
        printf("Patel, ");
        // exit in child and will not continue in parent
        exit(EXIT_SUCCESS);
    } else {
        // waiting for the child to finish
        wait(NULL);

       // prints the first name after the last name
        printf("Diya\n");

        // exit normally 
        exit(EXIT_SUCCESS);
    }

    // will not reach becasue parent and child both have exit commands
    return 0;
}
