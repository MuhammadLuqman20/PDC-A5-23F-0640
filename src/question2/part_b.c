
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int is_prime(int n)
{
    if (n < 2)
        return 0;

    for (int i = 2; i <= n / i; i++)
    {
        if (n % i == 0)
            return 0;
    }

    return 1;
}

int main(int argc, char *argv[])
{
    int rank, size;
    int range[2] = {0, 0};
    int local_count = 0;
    int *counts = NULL;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    /* Root reads the range from command-line arguments */
    if (rank == 0)
    {
        if (argc != 3)
        {
            printf("Usage: mpirun -np <processes> ./part_b <a> <b>\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        range[0] = atoi(argv[1]);
        range[1] = atoi(argv[2]);

        if (range[1] < range[0])
        {
            printf("Error: b must be greater than or equal to a.\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
    }

    /* Broadcast both values in one collective call */
    MPI_Bcast(range, 2, MPI_INT, 0, MPI_COMM_WORLD);

    int a = range[0];
    int b = range[1];

    /* Divide the complete range among processes */
    long long total_numbers = (long long)b - a + 1;
    long long chunk = (total_numbers + size - 1) / size;

    long long start = (long long)a + rank * chunk;
    long long end = start + chunk - 1;

    /* Clamp the final process's range to b */
    if (end > b)
        end = b;

    /* Count primes in the process's assigned sub-range */
    if (start <= b)
    {
        for (long long num = start; num <= end; num++)
        {
            if (is_prime((int)num))
                local_count++;
        }
    }

    /* Root allocates space for all local counts */
    if (rank == 0)
    {
        counts = malloc(size * sizeof(int));

        if (counts == NULL)
        {
            printf("Memory allocation failed.\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
    }

    /* Gather local counts at root */
    MPI_Gather(
        &local_count, 1, MPI_INT,
        counts, 1, MPI_INT,
        0, MPI_COMM_WORLD
    );

    /* Root displays results */
    if (rank == 0)
    {
        int total = 0;

        printf("========================================\n");
        printf("Parallel Prime Number Counting\n");
        printf("========================================\n");
        printf("Range: [%d, %d]\n", a, b);
        printf("Number of processes: %d\n\n", size);

        for (int i = 0; i < size; i++)
        {
            printf("Process %d local prime count: %d\n",
                   i, counts[i]);

            total += counts[i];
        }

        printf("\nTotal primes between %d and %d: %d\n",
               a, b, total);

        printf("Verification: %s\n",
               total == 9592 && a == 2 && b == 100000
                   ? "PASS"
                   : (a == 2 && b == 100000 ? "FAIL" : "Not checked"));

        printf("========================================\n");

        free(counts);
    }

    MPI_Finalize();

    return 0;
}
