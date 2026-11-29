
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define NUM_SIZES 3
#define NUM_PROCESSES 4
#define RUNS 5

typedef struct
{
    unsigned long long n;
    double serial[RUNS];
    double parallel[NUM_PROCESSES][RUNS];
    int serial_count;
    int parallel_count[NUM_PROCESSES];
} BenchmarkData;

int process_values[NUM_PROCESSES] = {1, 2, 4, 8};

int compare(const void *a, const void *b)
{
    double x = *(const double *)a;
    double y = *(const double *)b;

    return (x > y) - (x < y);
}

double get_median(double values[], int count)
{
    double sorted[RUNS];

    for (int i = 0; i < count; i++)
        sorted[i] = values[i];

    qsort(sorted, count, sizeof(double), compare);

    if (count % 2 == 1)
        return sorted[count / 2];

    return (sorted[count / 2 - 1] + sorted[count / 2]) / 2.0;
}

int find_size_index(BenchmarkData data[], unsigned long long n)
{
    for (int i = 0; i < NUM_SIZES; i++)
    {
        if (data[i].n == n)
            return i;
    }

    return -1;
}

int find_process_index(int p)
{
    for (int i = 0; i < NUM_PROCESSES; i++)
    {
        if (process_values[i] == p)
            return i;
    }

    return -1;
}

int main(void)
{
    BenchmarkData data[NUM_SIZES] = {
        {.n = 1000000},
        {.n = 10000000},
        {.n = 100000000}
    };

    FILE *input = fopen("results/raw_timings.csv", "r");

    if (input == NULL)
    {
        perror("Unable to open raw_timings.csv");
        return EXIT_FAILURE;
    }

    char line[256];

    // Skip CSV header
    if (fgets(line, sizeof(line), input) == NULL)
    {
        printf("CSV file is empty.\n");
        fclose(input);
        return EXIT_FAILURE;
    }

    // Read raw benchmark measurements
    while (fgets(line, sizeof(line), input))
    {
        char workload[32];
        unsigned long long n;
        int p, run;
        double time;

        if (sscanf(line, "%31[^,],%llu,%d,%d,%lf",
                   workload, &n, &p, &run, &time) != 5)
            continue;

        int size_index = find_size_index(data, n);

        if (size_index == -1 || run < 1 || run > RUNS ||
            !isfinite(time) || time <= 0.0)
            continue;

        if (strcmp(workload, "serial_sum") == 0)
        {
            if (p == 1 && data[size_index].serial_count < RUNS)
            {
                data[size_index].serial[
                    data[size_index].serial_count++
                ] = time;
            }
        }
        else if (strcmp(workload, "parallel_sum") == 0)
        {
            int process_index = find_process_index(p);

            if (process_index != -1 &&
                data[size_index].parallel_count[process_index] < RUNS)
            {
                data[size_index].parallel[process_index][
                    data[size_index].parallel_count[process_index]++
                ] = time;
            }
        }
    }

    fclose(input);

    FILE *output = fopen("results/metrics.csv", "w");

    if (output == NULL)
    {
        perror("Unable to create metrics.csv");
        return EXIT_FAILURE;
    }

    fprintf(output,
        "n,p,serial_time_sec,parallel_time_sec,"
        "speedup,efficiency,cost,overhead,serial_fraction\n");

    printf("\n");
    printf("=============================================================="
           "================================\n");
    printf("                 QUESTION 3 - METRICS ENGINE\n");
    printf("=============================================================="
           "================================\n");

    printf("%-12s %-4s %-12s %-12s %-10s %-10s %-12s %-12s %-12s\n",
           "n", "p", "Ts", "Tp", "Speedup", "Eff(%)",
           "Cost", "Overhead", "SerialFrac");

    printf("--------------------------------------------------------------------------------"
           "----------------\n");

    double efficiencies[NUM_SIZES][NUM_PROCESSES] = {0};
    int valid[NUM_SIZES][NUM_PROCESSES] = {0};

    for (int s = 0; s < NUM_SIZES; s++)
    {
        if (data[s].serial_count != RUNS)
        {
            printf("Error: Expected 5 serial runs for n=%llu, found %d\n",
                   data[s].n, data[s].serial_count);
            fclose(output);
            return EXIT_FAILURE;
        }

        double ts = get_median(data[s].serial, RUNS);

        for (int j = 0; j < NUM_PROCESSES; j++)
        {
            int p = process_values[j];

            if (data[s].parallel_count[j] != RUNS)
            {
                printf("Error: Expected 5 parallel runs for n=%llu, p=%d; found %d\n",
                       data[s].n, p, data[s].parallel_count[j]);
                fclose(output);
                return EXIT_FAILURE;
            }

            double tp = get_median(data[s].parallel[j], RUNS);

            double speedup = ts / tp;
            double efficiency = speedup / p;
            double cost = p * tp;
            double overhead = cost - ts;

            efficiencies[s][j] = efficiency;
            valid[s][j] = 1;

            printf("%-12llu %-4d %-12.6f %-12.6f %-10.4f %-10.2f %-12.6f %-12.6f ",
                   data[s].n, p, ts, tp, speedup,
                   efficiency * 100.0, cost, overhead);

            if (p == 1)
            {
                printf("%-12s\n", "N/A");

                fprintf(output,
                    "%llu,%d,%.9f,%.9f,%.6f,%.6f,%.9f,%.9f,N/A\n",
                    data[s].n, p, ts, tp, speedup,
                    efficiency, cost, overhead);
            }
            else
            {
                double serial_fraction =
                    (1.0 / speedup - 1.0 / p) / (1.0 - 1.0 / p);

                printf("%-12.6f\n", serial_fraction);

                fprintf(output,
                    "%llu,%d,%.9f,%.9f,%.6f,%.6f,%.9f,%.9f,%.6f\n",
                    data[s].n, p, ts, tp, speedup,
                    efficiency, cost, overhead, serial_fraction);
            }
        }
    }

    fclose(output);

    // Bonus: Estimate problem size for efficiency >= 0.6
    printf("\n\nBONUS: Estimated problem size for efficiency >= 60%%\n");
    printf("------------------------------------------------------\n");

    for (int j = 1; j < NUM_PROCESSES; j++)
    {
        int p = process_values[j];
        int found = 0;

        // Check whether any measured size already meets the target
        for (int s = 0; s < NUM_SIZES; s++)
        {
            if (valid[s][j] && efficiencies[s][j] >= 0.60)
            {
                printf("p=%d: At least %llu numbers (already achieved in measurements)\n",
                       p, data[s].n);
                found = 1;
                break;
            }
        }

        if (!found)
        {
            // Linear extrapolation using the two largest problem sizes
            int a = NUM_SIZES - 2;
            int b = NUM_SIZES - 1;

            double e1 = efficiencies[a][j];
            double e2 = efficiencies[b][j];

            double n1 = (double)data[a].n;
            double n2 = (double)data[b].n;

            double slope = (e2 - e1) / (n2 - n1);

            if (slope > 0.0)
            {
                double estimate = n2 + (0.60 - e2) / slope;

                printf("p=%d: Approximately %.0f numbers (rough linear extrapolation)\n",
                       p, estimate);
            }
            else
            {
                printf("p=%d: Cannot estimate reliably from current measurements.\n",
                       p);
            }
        }
    }

    printf("\nMetrics saved to: results/metrics.csv\n");

    return EXIT_SUCCESS;
}


