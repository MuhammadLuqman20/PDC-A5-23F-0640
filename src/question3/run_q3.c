
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    printf("\n====================================\n");
    printf(" Question 3 - C Benchmark Runner\n");
    printf("====================================\n\n");

    printf("[1/3] Compiling serial implementation...\n");

    if (system("gcc -O3 src/question3/part_a_serial.c -o src/question3/part_a_serial") != 0)
    {
        printf("Serial compilation failed!\n");
        return EXIT_FAILURE;
    }

    printf("[2/3] Compiling MPI implementation...\n");

    if (system("mpicc -O3 src/question3/part_a_parallel.c -o src/question3/part_a_parallel") != 0)
    {
        printf("MPI compilation failed!\n");
        return EXIT_FAILURE;
    }

    printf("[3/3] Compiling benchmark program...\n");

    if (system("gcc -O3 src/question3/benchmark.c -o src/question3/benchmark") != 0)
    {
        printf("Benchmark compilation failed!\n");
        return EXIT_FAILURE;
    }

    printf("\nAll programs compiled successfully!\n");
    printf("Starting benchmark...\n\n");

    if (system("./src/question3/benchmark") != 0)
    {
        printf("Benchmark execution failed!\n");
        return EXIT_FAILURE;
    }

    printf("\n====================================\n");
    printf(" Question 3 Completed Successfully\n");
    printf("====================================\n");

    return EXIT_SUCCESS;
}

