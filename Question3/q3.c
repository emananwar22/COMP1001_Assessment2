
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <errno.h>
#include <limits.h>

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

    char* end_N = NULL;
    char* end_threads = NULL;

    errno = 0;
    long parsed_N = strtol(argv[1], &end_N, 10);

    if (errno != 0 || end_N == argv[1] || *end_N != '\0' ||
        parsed_N <= 0 || parsed_N > INT_MAX) {
        fprintf(stderr, "N must be a positive integer.\n");
        return EXIT_FAILURE;
    }

    errno = 0;
    long parsed_threads = strtol(argv[2], &end_threads, 10);

    if (errno != 0 || end_threads == argv[2] || *end_threads != '\0' ||
        parsed_threads <= 0 || parsed_threads > INT_MAX) {
        fprintf(stderr, "Num_Threads must be a positive integer.\n");
        return EXIT_FAILURE;
    }

    int N = (int)parsed_N;
    int Num_Threads = (int)parsed_threads;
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
    int repetitions = 0;
    double total_seconds = 0.0;

    while (total_seconds < 3.0) {
        double start = omp_get_wtime();
        MMM(A, B, C, N);
        double end = omp_get_wtime();

        total_seconds += end - start;
        repetitions++;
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
