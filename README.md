# Parallel and Distributed Computing — Assignment 4

## 1. Project Title

**Parallel and Distributed Computing (PDC) — Assignment 4**

### Description

This project demonstrates parallel computing concepts using C, MPI (Message Passing Interface), and Python. It investigates how distributing computational work across multiple processes affects execution time and overall performance.

The project includes serial and parallel implementations, performance benchmarking, calculation of parallel performance metrics, and graphical visualization of experimental results.

**Chosen Workload: Option 1 — Parallel Summation**

The workload calculates the sum of integers from 1 to N. The serial implementation performs the computation using a single process, while the parallel implementation distributes the input range among multiple MPI processes. Each process calculates its local sum, and the partial results are combined at the root process using `MPI_Reduce`.

Three problem sizes are evaluated:

- 1,000,000
- 10,000,000
- 100,000,000

The benchmark uses 1, 2, 4, and 8 MPI processes, with five repetitions for each configuration.

---

## 2. Machine Specifications

The experiments were performed inside an Ubuntu virtual machine with the following specifications:

| Component | Specification |
|---|---|
| Processor | 11th Gen Intel Core i7-1185G7 @ 3.00 GHz |
| CPU cores available to VM | 2 virtual CPUs |
| CPU threads available to VM | 2 |
| Virtual sockets | 2 |
| RAM allocated to VM | 3.3 GiB |
| Operating System | Ubuntu 26.04.1 LTS |
| Compiler | GCC |
| Parallel Programming Library | OpenMPI |
| Programming Languages | C and Python |
| Plotting Library | Matplotlib |

**Note:** The virtual machine has access to two virtual CPUs. Experiments using 4 and 8 MPI processes therefore involve process oversubscription.

---

## 3. Dependencies and Execution

### Required Dependencies

- GCC compiler
- OpenMPI
- Python 3
- Matplotlib

### Install Dependencies

Run the following command on Ubuntu:

```bash
sudo apt update && sudo apt install build-essential openmpi-bin libopenmpi-dev python3 python3-matplotlib -y
```

### Run the Question 3 Pipeline

From the project root directory, execute:

```bash
gcc -O3 src/question3/run_q3.c -o run_q3 && ./run_q3 && gcc -O3 src/question3/metrics.c -o src/question3/metrics -lm && ./src/question3/metrics && python3 src/question3/part_c.py
```

This command performs the following operations:

1. Compiles and executes the serial and MPI benchmark through the C runner.
2. Generates raw benchmark timings.
3. Calculates performance metrics using the metrics engine.
4. Saves calculated metrics in `results/metrics.csv`.
5. Generates five performance visualization figures.

### Output Directories

- `results/raw_timings.csv` — Raw execution timings.
- `results/question3/median_timings.csv` — Median benchmark timings.
- `results/metrics.csv` — Calculated performance metrics.
- `figures/question3/` — Generated performance graphs.

---

## 4. Experimental Results

The following results were obtained from the Part B metrics engine.

Where:

- **Ts:** Serial execution time.
- **Tp:** Parallel execution time.
- **Speedup:** Ratio of serial execution time to parallel execution time.
- **Efficiency:** Speedup divided by the number of processes.
- **Cost:** Number of processes multiplied by parallel execution time.
- **Overhead:** Parallel cost minus serial execution time.

| N | Processes (p) | Ts (s) | Tp (s) | Speedup | Efficiency (%) | Cost | Overhead |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 1,000,000 | 1 | 0.000177 | 0.000188 | 0.9419 | 94.19 | 0.000188 | 0.000011 |
| 1,000,000 | 2 | 0.000177 | 0.000097 | 1.8262 | 91.31 | 0.000193 | 0.000017 |
| 1,000,000 | 4 | 0.000177 | 0.000154 | 1.1482 | 28.70 | 0.000615 | 0.000439 |
| 1,000,000 | 8 | 0.000177 | 0.000233 | 0.7578 | 9.47 | 0.001865 | 0.001688 |
| 10,000,000 | 1 | 0.001845 | 0.001876 | 0.9832 | 98.32 | 0.001876 | 0.000032 |
| 10,000,000 | 2 | 0.001845 | 0.000980 | 1.8834 | 94.17 | 0.001959 | 0.000114 |
| 10,000,000 | 4 | 0.001845 | 0.001068 | 1.7274 | 43.18 | 0.004272 | 0.002427 |
| 10,000,000 | 8 | 0.001845 | 0.001173 | 1.5723 | 19.65 | 0.009386 | 0.007541 |
| 100,000,000 | 1 | 0.020357 | 0.019554 | 1.0411 | 104.11 | 0.019554 | -0.000804 |
| 100,000,000 | 2 | 0.020357 | 0.010114 | 2.0129 | 100.64 | 0.020227 | -0.000130 |
| 100,000,000 | 4 | 0.020357 | 0.010438 | 1.9503 | 48.76 | 0.041753 | 0.021395 |
| 100,000,000 | 8 | 0.020357 | 0.011499 | 1.7703 | 22.13 | 0.091994 | 0.071637 |

**Note:** Small negative overhead and efficiency slightly above 100% are measurement variations caused by very short execution times, system scheduling, and timing noise. They do not indicate genuine superlinear performance.

---

## 5. Performance Visualizations

### 5.1 Execution Time vs. Number of Processes

This graph compares parallel execution time for different problem sizes as the number of MPI processes increases.

![Execution Time vs. Number of Processes](figures/question3/execution_time.png)

### 5.2 Speedup vs. Number of Processes

This graph shows the speedup achieved through parallel execution compared with the serial implementation. The ideal linear speedup is included for comparison.

![Speedup vs. Number of Processes](figures/question3/speedup.png)

### 5.3 Parallel Efficiency vs. Number of Processes

This graph illustrates how efficiently the available processes are utilized as the process count increases.

![Parallel Efficiency vs. Number of Processes](figures/question3/efficiency.png)

### 5.4 Total Overhead vs. Number of Processes

This graph illustrates the additional computational cost associated with parallel execution.

![Total Overhead vs. Number of Processes](figures/question3/overhead.png)

### 5.5 Combined Performance Dashboard

The dashboard combines execution time, speedup, efficiency, and overhead into a single visualization.

![Combined Performance Dashboard](figures/question3/dashboard.png)

---

## 6. Performance Analysis

The experimental results demonstrate the relationship between problem size, process count, execution time, speedup, efficiency, and parallel overhead. The parallel summation workload divides the input range among MPI processes. Each process computes a local sum, and the partial results are combined at the root process using `MPI_Reduce`.

For the problem size of 1,000,000, using two processes achieves a speedup of 1.8262 with an efficiency of 91.31%. However, increasing the process count to four and eight reduces efficiency to 28.70% and 9.47%, respectively. This indicates that communication and process-management overhead becomes significant compared with the actual computation. For smaller workloads, the parallelization overhead can outweigh the benefits of distributing the work.

For 10,000,000 integers, two processes achieve a speedup of 1.8834 and 94.17% efficiency. Four processes provide a speedup of 1.7274, while eight processes achieve 1.5723. Although execution time improves compared with the serial implementation, efficiency decreases as the number of processes increases. The additional processes introduce scheduling, synchronization, and communication overhead.

For the largest workload of 100,000,000 integers, two processes achieve the best measured speedup of 2.0129. The efficiency is slightly above 100%, which is attributable to measurement noise and differences in execution conditions rather than true superlinear scaling. Four and eight processes achieve speedups of 1.9503 and 1.7703, respectively. Their efficiencies decrease to 48.76% and 22.13%.

A major factor affecting scalability is the virtual machine configuration. The system provides only two virtual CPUs, while some experiments use four or eight MPI processes. This creates process oversubscription, where multiple processes compete for the same CPU resources. Context switching, scheduling delays, MPI communication, synchronization, and reduction operations contribute to parallel overhead.

The speedup curve shows that the program benefits considerably from two processes, especially for larger problem sizes. However, adding more processes does not produce proportional speedup. According to Amdahl's Law, the serial fraction of a program limits its maximum achievable speedup. In this workload, local summation is parallelizable, but MPI initialization, communication, synchronization, and final reduction introduce non-parallelizable or coordination-related work. The measured serial-fraction estimates should be interpreted cautiously because very short execution times produce timing noise.

Overall, the results demonstrate that parallel performance depends not only on the number of processes but also on workload size, available CPU resources, and communication overhead. Two processes provide the most effective configuration for this experimental environment. Increasing the workload can improve the benefit of parallel execution, but scalability remains limited by the available hardware and the overhead of MPI operations.

---

## 7. Conclusion

The experiments demonstrate the practical application of MPI-based parallel computing and performance evaluation. The largest workload achieved a speedup of approximately 2.01 using two processes. Increasing the number of processes beyond the available virtual CPUs reduced parallel efficiency because of oversubscription and overhead.

The results highlight the importance of selecting an appropriate process count and workload size when designing parallel applications.

---

**Repository:** [PDC Assignment 4 — GitHub](https://github.com/MuhammadLuqman20/PDC-A4-23F-0640)
