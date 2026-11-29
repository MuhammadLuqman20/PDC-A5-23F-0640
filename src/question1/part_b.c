
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mpi.h>

/* Check MPI operation errors and terminate all processes if needed. */
void check_mpi(int error, const char *operation)
{
    if (error != MPI_SUCCESS) {
        fprintf(stderr, "MPI Error during %s. Error code: %d\n",
                operation, error);
        MPI_Abort(MPI_COMM_WORLD, error);
        exit(EXIT_FAILURE);
    }
}

/* Version 1: Blocking ring communication. */
void blocking_ring(int rank, int size)
{
    int next = (rank + 1) % size;
    int prev = (rank - 1 + size) % size;

    int sent = rank;
    int received = -1;

    /* Even processes send first; odd processes receive first.
       This ordering prevents deadlock for an even process count. */
    if (rank % 2 == 0) {

        check_mpi(MPI_Send(&sent, 1, MPI_INT, next, 100,
                           MPI_COMM_WORLD),
                  "MPI_Send in blocking version");

        check_mpi(MPI_Recv(&received, 1, MPI_INT, prev, 100,
                           MPI_COMM_WORLD, MPI_STATUS_IGNORE),
                  "MPI_Recv in blocking version");

    } else {

        check_mpi(MPI_Recv(&received, 1, MPI_INT, prev, 100,
                           MPI_COMM_WORLD, MPI_STATUS_IGNORE),
                  "MPI_Recv in blocking version");

        check_mpi(MPI_Send(&sent, 1, MPI_INT, next, 100,
                           MPI_COMM_WORLD),
                  "MPI_Send in blocking version");
    }

    printf("Process %d: sent %d to P%d, received %d from P%d\n",
           rank, sent, next, received, prev);
}

/* Version 2: Non-blocking ring communication. */
void nonblocking_ring(int rank, int size)
{
    int next = (rank + 1) % size;
    int prev = (rank - 1 + size) % size;

    int sent = rank;
    int received = -1;

    MPI_Request requests[2];

    /* Post the receive operation without waiting for a message. */
    check_mpi(MPI_Irecv(&received, 1, MPI_INT, prev, 200,
                        MPI_COMM_WORLD, &requests[0]),
              "MPI_Irecv in non-blocking version");

    /* Post the send operation without waiting for completion. */
    check_mpi(MPI_Isend(&sent, 1, MPI_INT, next, 200,
                        MPI_COMM_WORLD, &requests[1]),
              "MPI_Isend in non-blocking version");

    /* Wait until both send and receive operations are completed. */
    check_mpi(MPI_Waitall(2, requests, MPI_STATUSES_IGNORE),
              "MPI_Waitall in non-blocking version");

    printf("Process %d: sent %d to P%d, received %d from P%d\n",
           rank, sent, next, received, prev);
}

int main(int argc, char *argv[])
{
    int rank, size;

    /* Initialize the MPI environment. */
    int error = MPI_Init(&argc, &argv);

    if (error != MPI_SUCCESS) {
        fprintf(stderr, "MPI initialization failed.\n");
        return EXIT_FAILURE;
    }

    /* Return MPI errors so they can be checked explicitly. */
    check_mpi(MPI_Comm_set_errhandler(MPI_COMM_WORLD, MPI_ERRORS_RETURN),
              "MPI_Comm_set_errhandler");

    /* Get the current process rank. */
    check_mpi(MPI_Comm_rank(MPI_COMM_WORLD, &rank),
              "MPI_Comm_rank");

    /* Get the total number of processes. */
    check_mpi(MPI_Comm_size(MPI_COMM_WORLD, &size),
              "MPI_Comm_size");

    /* This parity-based blocking algorithm requires an even process count. */
    if (size < 2 || size % 2 != 0) {
        if (rank == 0) {
            fprintf(stderr,
                    "Error: Use an even number of processes (at least 2).\n");
        }
        MPI_Abort(MPI_COMM_WORLD, 1);
        return EXIT_FAILURE;
    }

    /* Select the communication version using the command-line argument. */
    if (argc != 2) {
        if (rank == 0) {
            fprintf(stderr,
                    "Usage: mpirun -np P ./part_b blocking|nonblocking\n");
        }
        MPI_Abort(MPI_COMM_WORLD, 1);
        return EXIT_FAILURE;
    }

    if (strcmp(argv[1], "blocking") == 0) {
        blocking_ring(rank, size);
    }
    else if (strcmp(argv[1], "nonblocking") == 0) {
        nonblocking_ring(rank, size);
    }
    else {
        if (rank == 0) {
            fprintf(stderr,
                    "Invalid version. Use blocking or nonblocking.\n");
        }
        MPI_Abort(MPI_COMM_WORLD, 1);
        return EXIT_FAILURE;
    }

    /* Finalize the MPI environment. */
    error = MPI_Finalize();

    if (error != MPI_SUCCESS) {
        fprintf(stderr, "MPI finalization failed.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

