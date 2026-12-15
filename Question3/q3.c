/*
 * COMP1001 Computer Systems - Assessment 2, Question 3 starter code
 *
 * Complete the TODO sections to accept N and Num_Threads from the command
 * line, measure MMM(), and report average execution time and FLOP/s.
 * The supplied Bash script runs the required matrix sizes.
 *
 * Linux compile command: gcc -O3 -fopenmp q3.c -o q3
 */

#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

static void MMM(const float *A, const float *B, float *C, int N)
{
    /* Matrix multiplication is provided. Do not move allocation,
       initialisation or output into the timed section. */
#pragma omp parallel for collapse(2) schedule(static)
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            float sum = 0.0f;
            for (int k = 0; k < N; k++) {
                sum += A[row * N + k] * B[k * N + col];
            }
            C[row * N + col] = sum;
        }
    }
}

int main(int argc, char *argv[])
{
    /* TODO Q3A: Read and validate N and Num_Threads from argv[1] and argv[2]. */
    if (argc != 3) {
        fprintf(stderr, "Usage: %s N Num_Threads\n", argv[0]);
        return EXIT_FAILURE;
    }

    int N = atoi(argv[1]);                 /* Replace with checked parsing. */
    int Num_Threads = atoi(argv[2]);       /* Replace with checked parsing. */
    if (N <= 0 || Num_Threads <= 0) {
        fprintf(stderr, "N and Num_Threads must be positive integers.\n");
        return EXIT_FAILURE;
    }
    omp_set_num_threads(Num_Threads);

    size_t elements = (size_t)N * (size_t)N;
    float *A = (float *)malloc(elements * sizeof(float));
    float *B = (float *)malloc(elements * sizeof(float));
    float *C = (float *)malloc(elements * sizeof(float));
    if (A == NULL || B == NULL || C == NULL) {
        fprintf(stderr, "Could not allocate matrix memory.\n");
        free(A);
        free(B);
        free(C);
        return EXIT_FAILURE;
    }

    /* Initialise matrices before timing. */
    for (size_t i = 0; i < elements; i++) {
        A[i] = 1.0f;
        B[i] = 1.0f;
        C[i] = 0.0f;
    }

    /* TODO Q3A/Q3B: Repeat MMM until total measured time is at least 3 s.
       Place omp_get_wtime() immediately before and after each MMM() call.
       Keep allocation, initialisation and printing outside the timed calls. */
    int repetitions = 1;
    double total_seconds = 0.0;
    for (int run = 0; run < repetitions; run++) {
        double start = omp_get_wtime();
        MMM(A, B, C, N);
        double end = omp_get_wtime();
        total_seconds += end - start;
    }

    double average_seconds = total_seconds / repetitions;
    double flops_per_second = (2.0 * (double)N * N * N) / average_seconds;
    printf("N=%d Threads=%d Repetitions=%d Average time=%.6f s FLOP/s=%.6e\n",
           N, Num_Threads, repetitions, average_seconds, flops_per_second);

    free(A);
    free(B);
    free(C);
    return EXIT_SUCCESS;
}
