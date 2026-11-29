
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>

#define RUNS 5
#define NUM_SIZES 3
#define NUM_PROCESSES 4

unsigned long long sizes[NUM_SIZES] = {
    1000000,
    10000000,
    100000000
};

int processes[NUM_PROCESSES] = {1, 2, 4, 8};

double times[RUNS];

int compare(const void *a, const void *b)
{
    double x = *(const double *)a;
    double y = *(const double *)b;

    return (x > y) - (x < y);
}

double get_median(double values[])
{
    double sorted[RUNS];

    for (int i = 0; i < RUNS; i++)
        sorted[i] = values[i];

    qsort(sorted, RUNS, sizeof(double), compare);

    return sorted[RUNS / 2];
}

double measure_command(const char *command)
{
    FILE *pipe = popen(command, "r");

    if (pipe == NULL)
    {
        perror("popen failed");
        exit(EXIT_FAILURE);
    }

    char line[256];
    double measured_time = -1.0;

    while (fgets(line, sizeof(line), pipe))
    {
        if (sscanf(line, "Computation Time: %lf", &measured_time) == 1)
            break;
    }

    int status = pclose(pipe);

    if (status == -1 || !WIFEXITED(status) || WEXITSTATUS(status) != 0 ||
        measured_time < 0.0)
    {
        fprintf(stderr, "Benchmark command failed: %s\n", command);
        exit(EXIT_FAILURE);
    }

    return measured_time;
}

int main(void)
{
    FILE *raw = fopen("results/raw_timings.csv", "w");
    FILE *median = fopen("results/question3/median_timings.csv", "w");

    if (raw == NULL || median == NULL)
    {
        perror("Unable to open CSV files");
        return EXIT_FAILURE;
    }

    fprintf(raw, "workload,n,p,run,time_sec\n");
    fprintf(median, "workload,n,p,median_time_sec\n");

    printf("\nQuestion 3 - Performance Analyzer\n");

    for (int s = 0; s < NUM_SIZES; s++)
    {
        unsigned long long n = sizes[s];

        printf("\nProblem size: %llu\n", n);

        // Serial benchmark
        for (int r = 0; r < RUNS; r++)
        {
            char command[256];

            snprintf(command, sizeof(command),
                     "./src/question3/part_a_serial %llu",
                     n);

            times[r] = measure_command(command);

            fprintf(raw, "serial_sum,%llu,1,%d,%.9f\n",
                    n, r + 1, times[r]);
        }

        double serial_median = get_median(times);

        fprintf(median, "serial_sum,%llu,1,%.9f\n",
                n, serial_median);

        printf("Serial median: %.9f seconds\n", serial_median);

        // Parallel benchmark
        for (int p = 0; p < NUM_PROCESSES; p++)
        {
            int np = processes[p];

            for (int r = 0; r < RUNS; r++)
            {
                char command[512];

                snprintf(command, sizeof(command),
                         "mpirun --oversubscribe -np %d "
                         "src/question3/part_a_parallel %llu",
                         np, n);

                times[r] = measure_command(command);

                fprintf(raw, "parallel_sum,%llu,%d,%d,%.9f\n",
                        n, np, r + 1, times[r]);
            }

            double parallel_median = get_median(times);

            fprintf(median, "parallel_sum,%llu,%d,%.9f\n",
                    n, np, parallel_median);

            printf("MPI p=%d median: %.9f seconds\n",
                   np, parallel_median);
        }
    }

    fclose(raw);
    fclose(median);

    printf("\nBenchmark completed successfully!\n");
    printf("Raw timings: results/raw_timings.csv\n");
    printf("Median timings: results/question3/median_timings.csv\n");

    return EXIT_SUCCESS;
}

