/**
    @file Life.c
    @author Diya Patel 
    This program will stimulate the "Game of Life" by using an array of cells.
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

/* global grid dimensions M is for the row and N is for the number of colums */ 
static int M, N;
/* the current generation */ 
static int *grid; 
/* the next generation */   
static int *newgrid;   

/**
    Struct for passing cell coordinates to the thread 
*/
struct cell_param {
    // the row index of the cell
    int i;
    // the column index of the cell
    int j;
};

/**
    This function is for using a thread to compute the next state of a single cell.

    @param arg a pointer to the struct which contains the row index and the column index
*/
void *life_thread(void *arg) {

    // creating a struct with the coordinates
    struct cell_param *p = (struct cell_param *)arg;
    int i = p->i;
    int j = p->j;
   // freeing the struct
    free(p);

    // count for the living neighbors with a wrap around
    int count = 0;

    // the offsets for the neighbors which cover 8 neighbors
    int rowOffsets[8] = { -1, -1, -1,  0, 0, 1, 1, 1 };
    int colOffsets[8] = { -1,  0,  1, -1, 1,-1, 0, 1 };

    for (int k = 0; k < 8; ++k) {
        int ni = (i + rowOffsets[k] + M) % M;
        int nj = (j + colOffsets[k] + N) % N;
        count += grid[ni * N + nj];
    }

    // the linear inde for the current cell
    int index = i * N + j;
    // the current cell state
    int currentState = grid[index];
    // the next state of the cel, which is defautled to the current state
    int nextState = currentState;

    // using the game of life rules
    if (currentState == 1) {
        // survives with only 3 or 3 neighbors
        if (count < 2 || count > 3) {
            nextState = 0;
        }
    } 
    else {
        // deal cell with 3 neighbors becomes live
        if (count == 3) {
            nextState = 1;
        } 
    }
    // storing the computed state
    newgrid[index] = nextState;
}

/**
    This method prints a grid buffer to stdout
    @param g a pointer to the grid buffer
*/
void print_grid(int *g) {

    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < N; ++j) {
            printf("%d", g[i * N + j]);
            if (j < N - 1) putchar(' ');
        }
        putchar('\n');
    }
}

/**
    The enterance into the program which will read the input, initialize the grids, and run the Game of Life. 
    @param argc the argument counter 
    @param argv the argument vector
    @return EXIT_SUCCESS if the program runs successfully
*/
int main(int argc, char *argv[]) {

    //checking for right amount of inputs
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <num_generations>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // opening the input file to read
    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // reading the grid dimensions
    if (fscanf(fp, "%d %d", &M, &N) != 2) {
        fprintf(stderr, "Invalid input format\n");
        fclose(fp);
        return EXIT_FAILURE;
    }
    
    // allocating memory for the two grids
    grid   = malloc(M * N * sizeof(int));
    newgrid= malloc(M * N * sizeof(int));
    // checking to see if there is a problem with allocation
    if (!grid || !newgrid) {
        fprintf(stderr, "Memory allocation failed\n");
        fclose(fp);
        return EXIT_FAILURE;
    }

    // loading the initial cell states
    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < N; ++j) {
            if (fscanf(fp, "%d", &grid[i * N + j]) != 1) {
                fprintf(stderr, "Invalid cell data\n");
                fclose(fp);
                return EXIT_FAILURE;
            }
        }
    }
    fclose(fp);

    // the number of generations to simulate
    int generations = atoi(argv[2]);

    // printing the inital grid for Generation 0
    printf("Generation 0:\n");
    print_grid(grid);
    putchar('\n');

    // allocating the array to hold thread handles
    pthread_t *threads = malloc(M * N * sizeof(pthread_t));
    if (!threads) {
        fprintf(stderr, "Thread array allocation failed\n");
        return EXIT_FAILURE;
    }

    // running simulation with the main generation loop
    for (int gen = 1; gen <= generations; ++gen) {
        int tidx = 0;
        // creating M*N threads
        for (int i = 0; i < M; ++i) {
            for (int j = 0; j < N; ++j) {
                struct cell_param *p = malloc(sizeof(*p));
                if (!p) {
                    fprintf(stderr, "Parameter alloc failed\n");
                    return EXIT_FAILURE;
                }
                p->i = i;
                p->j = j;
                if (pthread_create(&threads[tidx++], NULL, life_thread, p) != 0) {
                    perror("pthread_create");
                    return EXIT_FAILURE;
                }
            }
        }
       // waiting for threads to finish and joining them
        for (int k = 0; k < M * N; ++k) {
            pthread_join(threads[k], NULL);
        }

        // swapping the current and next grids
        int *temp = grid;
        grid = newgrid;
        newgrid = temp;

        // printing the current generation grid
        printf("Generation %d:\n", gen);
        print_grid(grid);
        if (gen < generations) putchar('\n');
    }

    // cleaning up buffers and threads
    free(grid);
    free(newgrid);
    free(threads);
    return EXIT_SUCCESS;
}
