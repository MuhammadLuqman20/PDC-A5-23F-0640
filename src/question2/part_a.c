
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define N 1000000

int main(int argc, char *argv[])
{
    int rank, size;

    // Initialize the MPI environment.
    int error = MPI_Init(&argc, &argv);

    if (error != MPI_SUCCESS) {
        fprintf(stderr, "MPI initialization failed.\n");
        return EXIT_FAILURE;
    }

    // Return MPI errors so they can be checked.
    MPI_Comm_set_errhandler(MPI_COMM_WORLD, MPI_ERRORS_RETURN);

    // Get the rank of the current process.
    if (MPI_Comm_rank(MPI_COMM_WORLD, &rank) != MPI_SUCCESS) {
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    // Get the total number of processes.
    if (MPI_Comm_size(MPI_COMM_WORLD, &size) != MPI_SUCCESS) {
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    // N must be evenly divisible by the number of processes.
    if (N % size != 0) {
        if (rank == 0) {
            printf("Error: N must be divisible by process count.\n");
        }
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    int chunk_size = N / size;

    int *arr = NULL;
    int *local_arr = malloc(chunk_size * sizeof(int));

    if (local_arr == NULL) {
        fprintf(stderr, "Memory allocation failed at process %d\n", rank);
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    long long local_sum = 0;
    long long global_sum = 0;

    // Root process initializes the complete array.
    if (rank == 0) {
        arr = malloc(N * sizeof(int));

        if (arr == NULL) {
            fprintf(stderr, "Root memory allocation failed.\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        for (int i = 0; i < N; i++) {
            arr[i] = i + 1;
        }
    }

    // Start timing the parallel section.
    double start_time = MPI_Wtime();

    // Scatter equal chunks of the array to all processes.
    if (MPI_Scatter(arr, chunk_size, MPI_INT,
                    local_arr, chunk_size, MPI_INT,
                    0, MPI_COMM_WORLD) != MPI_SUCCESS) {
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    // Each process calculates the sum of its local array.
    for (int i = 0; i < chunk_size; i++) {
        local_sum += local_arr[i];
    }

    // Reduce all local sums into one global sum at root.
    if (MPI_Reduce(&local_sum, &global_sum, 1,
                   MPI_LONG_LONG, MPI_SUM, 0,
                   MPI_COMM_WORLD) != MPI_SUCCESS) {
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    // Stop timing after the reduction is completed.
    double end_time = MPI_Wtime();

    // Root verifies the parallel result using the mathematical formula.
    if (rank == 0) {
        long long expected_sum = ((long long)N * (N + 1)) / 2;

        printf("========================================\n");
        printf("Parallel Array Sum using MPI\n");
        printf("========================================\n");
        printf("Number of processes : %d\n", size);
        printf("Array size          : %d\n", N);
        printf("Global sum          : %lld\n", global_sum);
        printf("Expected sum        : %lld\n", expected_sum);

        if (global_sum == expected_sum) {
            printf("Verification        : PASS\n");
        } else {
            printf("Verification        : FAIL\n");
        }

        printf("Parallel time       : %.6f seconds\n", end_time - start_time);
        printf("========================================\n");
    }

    // Free allocated memory.
    free(local_arr);

    if (rank == 0) {
        free(arr);
    }

    // Finalize the MPI environment.
    error = MPI_Finalize();

    if (error != MPI_SUCCESS) {
        fprintf(stderr, "MPI finalization failed.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

