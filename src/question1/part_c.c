
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

void check_mpi(int error, const char *operation)
{
    if (error != MPI_SUCCESS) {
        fprintf(stderr, "MPI Error during %s. Error code: %d\n",
                operation, error);
        MPI_Abort(MPI_COMM_WORLD, error);
        exit(EXIT_FAILURE);
    }
}

int main(int argc, char *argv[])
{
    int rank, size;

    // Initialize the MPI environment.
    int error = MPI_Init(&argc, &argv);

    if (error != MPI_SUCCESS) {
        fprintf(stderr, "MPI initialization failed.\n");
        return EXIT_FAILURE;
    }

    // Allow MPI errors to be returned for explicit checking.
    check_mpi(MPI_Comm_set_errhandler(MPI_COMM_WORLD, MPI_ERRORS_RETURN),
              "MPI_Comm_set_errhandler");

    // Get the rank of the current process.
    check_mpi(MPI_Comm_rank(MPI_COMM_WORLD, &rank),
              "MPI_Comm_rank");

    // Get the total number of processes.
    check_mpi(MPI_Comm_size(MPI_COMM_WORLD, &size),
              "MPI_Comm_size");

    // Allocate arrays for local data and received data.
    int *local_data = malloc(size * sizeof(int));
    int *recv_buf = malloc(size * sizeof(int));

    if (local_data == NULL || recv_buf == NULL) {
        fprintf(stderr, "Memory allocation failed at process %d\n", rank);
        MPI_Abort(MPI_COMM_WORLD, 1);
        return EXIT_FAILURE;
    }

    // Initialize local_data and recv_buf.
    for (int i = 0; i < size; i++) {
        local_data[i] = rank * 10 + i;
        recv_buf[i] = -1;
    }

    // Store own data in the corresponding receive-buffer position.
    // No MPI communication is needed with the current process itself.
    recv_buf[rank] = local_data[rank];

    /*
       All-to-all communication using only MPI_Send and MPI_Recv.

       Deadlock-safe strategy:
       Lower-ranked process sends first and then receives.
       Higher-ranked process receives first and then sends.

       This consistent ordering prevents circular waiting.
    */
    for (int peer = 0; peer < size; peer++) {

        // Skip communication with the current process.
        if (peer == rank) {
            continue;
        }

        if (rank < peer) {

            // Send the value intended for the peer process.
            check_mpi(MPI_Send(&local_data[peer], 1, MPI_INT,
                               peer, 300, MPI_COMM_WORLD),
                      "MPI_Send");

            // Receive the value sent by the peer process.
            check_mpi(MPI_Recv(&recv_buf[peer], 1, MPI_INT,
                               peer, 300, MPI_COMM_WORLD,
                               MPI_STATUS_IGNORE),
                      "MPI_Recv");

        } else {

            // Receive the value sent by the lower-ranked peer.
            check_mpi(MPI_Recv(&recv_buf[peer], 1, MPI_INT,
                               peer, 300, MPI_COMM_WORLD,
                               MPI_STATUS_IGNORE),
                      "MPI_Recv");

            // Send the value intended for the peer process.
            check_mpi(MPI_Send(&local_data[peer], 1, MPI_INT,
                               peer, 300, MPI_COMM_WORLD),
                      "MPI_Send");
        }
    }

    // Print the complete receive buffer.
    printf("Process %d: recv_buf = [", rank);

    for (int i = 0; i < size; i++) {
        printf("%d", recv_buf[i]);

        if (i < size - 1) {
            printf(", ");
        }
    }

    printf("]\n");

    // Release dynamically allocated memory.
    free(local_data);
    free(recv_buf);

    // Finalize the MPI environment.
    error = MPI_Finalize();

    if (error != MPI_SUCCESS) {
        fprintf(stderr, "MPI finalization failed.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}


