
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

// Function to handle MPI errors
void check_mpi(int error, const char *operation)
{
    if (error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI Error during %s. Error code: %d\n",
                operation, error);

        // Terminate all processes if an MPI operation fails
        MPI_Abort(MPI_COMM_WORLD, error);
        exit(EXIT_FAILURE);
    }
}

int main(int argc, char *argv[])
{
    int rank, size;
    int x;
    int error;

    // Initialize the MPI environment
    error = MPI_Init(&argc, &argv);

    if (error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI initialization failed.\n");
        return EXIT_FAILURE;
    }

    // Allow MPI errors to be returned so they can be checked
    check_mpi(MPI_Comm_set_errhandler(MPI_COMM_WORLD,
                                      MPI_ERRORS_RETURN),
              "MPI_Comm_set_errhandler");

    // Get the rank (ID) of the current process
    check_mpi(MPI_Comm_rank(MPI_COMM_WORLD, &rank),
              "MPI_Comm_rank");

    // Get the total number of processes
    check_mpi(MPI_Comm_size(MPI_COMM_WORLD, &size),
              "MPI_Comm_size");

    // Ensure that exactly 4 processes are running
    if (size != 4)
    {
        if (rank == 0)
            printf("Error: Run with exactly 4 processes.\n");

        // Abort all processes if the process count is incorrect
        MPI_Abort(MPI_COMM_WORLD, 1);
        return EXIT_FAILURE;
    }

    if (rank == 0)
    {
        // Process 0 initializes the integer value
        x = 42;

        // Send x to Process 1 using tag 10
        check_mpi(MPI_Send(&x, 1, MPI_INT, 1, 10,
                           MPI_COMM_WORLD),
                  "MPI_Send from P0 to P1");

        printf("Process 0: Initialized x = 42 and sent %d to Process 1\n", x);
    }

    else if (rank == 1)
    {
        // Receive the integer from Process 0 with tag 10
        check_mpi(MPI_Recv(&x, 1, MPI_INT, 0, 10,
                           MPI_COMM_WORLD, MPI_STATUS_IGNORE),
                  "MPI_Recv at P1");

        int received = x;

        // Multiply the received value by 2
        x = x * 2;

        // Send the updated value to Process 2 using tag 20
        check_mpi(MPI_Send(&x, 1, MPI_INT, 2, 20,
                           MPI_COMM_WORLD),
                  "MPI_Send from P1 to P2");

        printf("Process 1: Received %d from Process 0, sent %d to Process 2\n",
               received, x);
    }

    else if (rank == 2)
    {
        // Receive the integer from Process 1 with tag 20
        check_mpi(MPI_Recv(&x, 1, MPI_INT, 1, 20,
                           MPI_COMM_WORLD, MPI_STATUS_IGNORE),
                  "MPI_Recv at P2");

        int received = x;

        // Add 10 to the received value
        x = x + 10;

        // Send the updated value to Process 3 using tag 30
        check_mpi(MPI_Send(&x, 1, MPI_INT, 3, 30,
                           MPI_COMM_WORLD),
                  "MPI_Send from P2 to P3");

        printf("Process 2: Received %d from Process 1, sent %d to Process 3\n",
               received, x);
    }

    else if (rank == 3)
    {
        // Receive the final integer from Process 2 with tag 30
        check_mpi(MPI_Recv(&x, 1, MPI_INT, 2, 30,
                           MPI_COMM_WORLD, MPI_STATUS_IGNORE),
                  "MPI_Recv at P3");

        // Display the final calculated value
        printf("Process 3: Received final value = %d\n", x);
    }

    // Finalize the MPI environment after communication is complete
    error = MPI_Finalize();

    if (error != MPI_SUCCESS)
    {
        fprintf(stderr, "MPI finalization failed.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
