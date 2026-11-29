
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define M 8

int main(int argc, char *argv[])
{
    int rank, size;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    /* M must be divisible by the number of processes */
    if (M % size != 0)
    {
        if (rank == 0)
            printf("Error: Number of processes must divide M = %d.\n", M);

        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    int rows_per_process = M / size;

    int x[M];
    int *A = NULL;
    int *local_A = malloc(rows_per_process * M * sizeof(int));

    int local_y[rows_per_process];
    int y[M];

    if (local_A == NULL)
    {
        printf("Memory allocation failed at process %d.\n", rank);
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    /* Root initializes matrix A and vector x */
    if (rank == 0)
    {
        A = malloc(M * M * sizeof(int));

        if (A == NULL)
        {
            printf("Matrix allocation failed.\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        for (int i = 0; i < M; i++)
        {
            x[i] = i + 1;

            for (int j = 0; j < M; j++)
            {
                A[i * M + j] = i + j;
            }
        }
    }

    /* Broadcast the complete vector x to all processes */
    MPI_Bcast(x, M, MPI_INT, 0, MPI_COMM_WORLD);

    /* Scatter equal matrix rows among all processes */
    MPI_Scatter(
        A, rows_per_process * M, MPI_INT,
        local_A, rows_per_process * M, MPI_INT,
        0, MPI_COMM_WORLD
    );

    /* Each process calculates its assigned rows */
    for (int i = 0; i < rows_per_process; i++)
    {
        local_y[i] = 0;

        for (int j = 0; j < M; j++)
        {
            local_y[i] += local_A[i * M + j] * x[j];
        }
    }

    /* Gather local result vectors at root */
    MPI_Gather(
        local_y, rows_per_process, MPI_INT,
        y, rows_per_process, MPI_INT,
        0, MPI_COMM_WORLD
    );

    /* Root verifies parallel result against serial result */
    if (rank == 0)
    {
        int serial_y[M];
        int correct = 1;

        for (int i = 0; i < M; i++)
        {
            serial_y[i] = 0;

            for (int j = 0; j < M; j++)
            {
                serial_y[i] += (i + j) * (j + 1);
            }
        }

        printf("========================================\n");
        printf("MPI Matrix-Vector Multiplication\n");
        printf("========================================\n");
        printf("Number of processes: %d\n", size);
        printf("Matrix size: %d x %d\n", M, M);

        printf("\nParallel result y:\n");
        printf("[ ");

        for (int i = 0; i < M; i++)
        {
            printf("%d ", y[i]);

            if (y[i] != serial_y[i])
                correct = 0;
        }

        printf("]\n");

        printf("\nSerial result y:\n");
        printf("[ ");

        for (int i = 0; i < M; i++)
            printf("%d ", serial_y[i]);

        printf("]\n");

        printf("\nVerification: %s\n",
               correct ? "PASS" : "FAIL");

        printf("========================================\n");

        free(A);
    }

    free(local_A);

    MPI_Finalize();

    return 0;
}
