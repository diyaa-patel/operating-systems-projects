/**
  @file pipingHot.c
  @author Diya Patel 
  This program will read a line of text, then forks a child for each word, children sleep randomly then write their word 
  back through a pipe, then the parent reads the prints them in random order.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <errno.h>

int main(void) {
    // buffer for the input line
    char *line = NULL;
    size_t len = 0;
    // pipe file descriptor
    int fd[2];

    // creating the pipe and printing error if there is a problem
    if (pipe(fd) < 0) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    // reading the entire line
    if (getline(&line, &len, stdin) < 0) {
        // if there is no input
        if (feof(stdin)) {
			return EXIT_SUCCESS;  
		} else { 		
            perror("getline");
            exit(EXIT_FAILURE);
		} 
    }
    // removing the newline if there is
    line[strcspn(line, "\n")] = '\0';

    // for random sleep durations
    srand((unsigned)time(NULL) ^ getpid());

    // tokenizing the line into words and forking a child for each word
    for (char *word = strtok(line, " \t"); word != NULL; word = strtok(NULL, " \t")) {
        pid_t pid = fork();

        // if the fork call fails
        if (pid < 0) {
           
            perror("fork failed");
            exit(EXIT_FAILURE);
        }

        // child process starts 
        if (pid == 0) {
            // closing the read end
            close(fd[0]);               

            // sleeping between 0-4 
            int delay = rand() % 5;
            sleep(delay);

            // writing the word into the pipe 
            ssize_t wlen = strlen(word);
            if (write(fd[1], word, wlen) < 0) {
                perror("write word failed");
                _exit(EXIT_FAILURE);
            }
            // writing a newline delimiter
            if (write(fd[1], "\n", 1) < 0) {
                perror("write newline failed");
                exit(EXIT_FAILURE);
            }
            // closing the writing
            close(fd[1]);  
            // child exits            
            exit(EXIT_SUCCESS);        
        }

        // parent continues loop to create next child
    }

    // parent process after all the children are done
	// closing the writing end
    close(fd[1]);                  

    // reading and printing each character until the end of the line
    char ch;
    while (1) {
        ssize_t r = read(fd[0], &ch, 1);
        if (r > 0) {
            putchar(ch);
        } else if (r == 0) {
            break;
		// exit faulure if negative value
        } else {
            perror("read failed");
            exit(EXIT_FAILURE);
        }
    }

    // closing the reading end
    close(fd[0]);	
    // freeing line from buffer
    free(line);                   
    return 0;
}