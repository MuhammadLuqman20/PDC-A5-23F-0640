#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    uint64_t n = 0;

    if (rank == 0)
    {
        if (argc != 2)
        {
            fprintf(stderr, "Usage: mpirun -np <p> ./part_a_parallel <n>\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        n = strtoull(argv[1], NULL, 10);
    }

    MPI_Bcast(&n, 1, MPI_UINT64_T, 0, MPI_COMM_WORLD);

    uint64_t chunk = n / size;
    uint64_t remainder = n % size;

    uint64_t start = rank * chunk +
                     (rank < remainder ? rank : remainder) + 1;

    uint64_t count = chunk + (rank < remainder ? 1 : 0);
    uint64_t end = start + count - 1;

    uint64_t local_sum = 0;

    MPI_Barrier(MPI_COMM_WORLD);

    double start_time = MPI_Wtime();

    for (uint64_t i = start; count > 0 && i <= end; i++)
    {
        local_sum += i;
    }

    uint64_t global_sum = 0;

    MPI_Reduce(
        &local_sum,
        &global_sum,
        1,
        MPI_UINT64_T,
        MPI_SUM,
        0,
        MPI_COMM_WORLD
    );

    double local_time = MPI_Wtime() - start_time;
    double computation_time = 0.0;

    MPI_Reduce(
        &local_time,
        &computation_time,
        1,
        MPI_DOUBLE,
        MPI_MAX,
        0,
        MPI_COMM_WORLD
    );

    if (rank == 0)
    {
        printf("====================================\n");
        printf("MPI Parallel Sum\n");
        printf("====================================\n");
        printf("Number of processes: %d\n", size);
        printf("Input n: %" PRIu64 "\n", n);
        printf("Parallel Sum: %" PRIu64 "\n", global_sum);
        printf("Computation Time: %.9f\n", computation_time);
        printf("====================================\n");
    }

    MPI_Finalize();

    return 0;
}
