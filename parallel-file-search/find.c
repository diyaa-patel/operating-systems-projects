/**
    @file find.c
    @author Diya Patel 
    This program will display each line a given word appears in a set of files. 
*/

// for getline() 
#define _GNU_SOURCE    
#include <stdio.h>    
#include <stdlib.h>    
#include <string.h>    
#include <unistd.h>    
#include <sys/types.h> 
#include <sys/wait.h>  

/**
    This method will open the given file and read it line by line. 
    For each line, tokenize on whitespace and compare tokens to the target word.
    If a match is found, print the filename and the full line.

    @param word the target word to search for
    @param filename the name of the file to find
*/
void search_in_file(const char *word, const char *filename) {

    // opening file and reading
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        // if fopen fails it will print an error and exit
        perror(filename);
        exit(EXIT_FAILURE);
    }

    // a pointer for the getline
    char *line = NULL;     
    // size of the allocated buffer
    size_t len = 0;  
    // the number of characters read by getline
    ssize_t read;         

    // reading single until EOF 
    while ((read = getline(&line, &len, fp)) != -1) {
       // duplcating the line to modify later
        char *copy = strdup(line);
        if (!copy) {
            perror("strdup");
            break;
        }

        // tokenize spaces, tabs, or new lines
        char *tok = strtok(copy, " \t\n");
        while (tok) {
            // comparing each token to the target word
            if (strcmp(tok, word) == 0) {
                // if there is a match, print filename and the original line
                printf("%s: %s", filename, line);
                if (line[strlen(line)-1] != '\n') {
                    putchar('\n'); 
                }
                break; 
            }
            tok = strtok(NULL, " \t\n");
        }
        // freeing the duplicate buffer 
        free(copy); 
    }

    // freeing the buffer allocated by getline 
    free(line); 
    fclose(fp);   
    // child process exits after the search is done 
    exit(EXIT_SUCCESS);
}

/**
    This is the entry point of the program. 
    @param argc the number of command line arguments
    @param argv array of argument strings 
    @return EXIT_SUCCESS if all operations are successes 
*/
int main(int argc, char *argv[]) {

    //checking there is at least 1-5 files
    if (argc < 3 || argc > 7) {
        fprintf(stderr, "Usage: %s <word> <file1> [file2 ... file5]\n", argv[0]);
        return EXIT_FAILURE;
    }
    // the target word 
    const char *word = argv[1]; 

    // looping over each filename 
    for (int i = 2; i < argc; i++) {
        // forking a new process 
        pid_t pid = fork();  
        if (pid < 0) {
            // if there is an error when forking
            perror("fork");
            return EXIT_FAILURE;
        } else if (pid == 0) {
            // child process for performing on one file
            search_in_file(word, argv[i]);
            // search_in_file exits on success/failure
        }
        // parent continues onto the next child
    }

    // parent waiting for all children processes 
    for (int i = 2; i < argc; i++) {
        wait(NULL);
    }
    // children are done and the parent exits 
    return EXIT_SUCCESS;  
}
