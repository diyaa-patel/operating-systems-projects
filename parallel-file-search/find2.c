/**
    @file find2.c
    @author Diya Patel 
    This program will display each line a given word appears in a set of files.
    It use pthreads to do this.
*/

#define _GNU_SOURCE
#include <sys/types.h>
#include <stdio.h>      
#include <stdlib.h>     
#include <string.h>  
#include <pthread.h>    

// struct for passing args for each search thread
typedef struct {
    // the target word
    const char *word;
    // the file to search 
    const char *filename; 
} thread_arg_t;

/**
    The thread entry point is here where it opens a specified file 
    then reads in the file line by line and tokenizes the white spaces 
    and pritns out the matches with the filename prefix 

    @param arg_ptr a pointer to a thread_arg_t containing word and filename
    @return returns NULL by thread exit
*/
void *search_in_file_thread(void *arg_ptr) {
    // casting an argument to the struct
    thread_arg_t *arg = (thread_arg_t *)arg_ptr;
    // opening the file for readng 
    FILE *fp = fopen(arg->filename, "r");

    // if there is a failure with reading file
    if (!fp) {
        perror(arg->filename);
        pthread_exit(NULL);
    }

    char *line = NULL;
    size_t len = 0;
    ssize_t nread;

    // reading each line from the file
    while ((nread = getline(&line, &len, fp)) != -1) {

        // duplicatng the line for tokenizing
        char *copy = strdup(line);
        // throwing error if there is a problem when duplicating
        if (!copy) {
            perror("strdup");
            break;
        }

        // tokenizing any space, tab, or newline
        char *tok = strtok(copy, " \t\n\r");
        while (tok) {
            if (strcmp(tok, arg->word) == 0) {
                printf("%s: %s", arg->filename, line);
                // make sure there is a newline if missing
                if (line[nread - 1] != '\n') {
                    putchar('\n');
                }
                break;
            }
            // moving onto the next token
            tok = strtok(NULL, " \t\n\r");
        }
        // freeing the duplicated buffer
        free(copy);
    }
    // freeing the line buffer and closing the file
    free(line);
    fclose(fp);
    pthread_exit(NULL);
}

/**
   This method is the main entry point and parses through the command line

   @param argc the number of command-line arguments
   @param argv the array of arguments
   @return EXIT_SUCCESS on success
 */
int main(int argc, char *argv[]) {
    // validating the number of arguments
    if (argc < 3 || argc > 7) {
        fprintf(stderr, "Usage: %s <word> <file1> [file2 ... file5]\n", argv[0]);
        return EXIT_FAILURE;
    }

    // the num of files 
    int nfiles = argc - 2;
    // array to hold the thread ids 
    pthread_t threads[nfiles];
    // array to hold the per thread args
    thread_arg_t args[nfiles];
    // the target word
    const char *word = argv[1];

    // creating a thread for each file
    for (int i = 0; i < nfiles; i++) {
        // populating the arf struct for the thread
        args[i].word = word;
        args[i].filename = argv[i + 2];

        // spawing the thread and passing a poiter to its arg[i] 
        int rc = pthread_create(&threads[i], NULL, search_in_file_thread, &args[i]);
        
        // if there is a failure with thread creation
        if (rc) {
            fprintf(stderr, "Error: pthread_create failed for %s\n", args[i].filename);
            return EXIT_FAILURE;
        }
    }

    // waiting for all threads to finish
    for (int i = 0; i < nfiles; i++) {
        pthread_join(threads[i], NULL);
    }

    return EXIT_SUCCESS;
}
