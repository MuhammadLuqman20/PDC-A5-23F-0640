
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>

double get_time()
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);

    return ts.tv_sec + ts.tv_nsec / 1000000000.0;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: ./part_a_serial <n>\n");
        return EXIT_FAILURE;
    }

    uint64_t n = strtoull(argv[1], NULL, 10);
    uint64_t sum = 0;

    double start = get_time();

    for (uint64_t i = 1; i <= n; i++)
    {
        sum += i;
    }

    double end = get_time();

    printf("Serial Sum: %" PRIu64 "\n", sum);
    printf("Computation Time: %.9f\n", end - start);

    return EXIT_SUCCESS;
}

