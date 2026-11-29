
import csv
import os
import matplotlib.pyplot as plt

# Input and output paths
INPUT_FILE = "results/metrics.csv"
OUTPUT_DIR = "figures/question3"

os.makedirs(OUTPUT_DIR, exist_ok=True)

# Read metrics CSV
data = {}

with open(INPUT_FILE, "r", newline="") as file:
    reader = csv.DictReader(file)

    for row in reader:
        n = int(row["n"])
        p = int(row["p"])

        if n not in data:
            data[n] = {}

        data[n][p] = {
            "execution_time": float(row["parallel_time_sec"]),
            "speedup": float(row["speedup"]),
            "efficiency": float(row["efficiency"]),
            "overhead": float(row["overhead"])
        }

problem_sizes = sorted(data.keys())

# All process counts available in CSV
process_counts = sorted({
    p for n in data for p in data[n]
})

# Plot styling
plt.rcParams.update({
    "figure.figsize": (9, 6),
    "axes.grid": True,
    "grid.alpha": 0.3,
    "font.size": 10
})


# --------------------------------------------------
# 1. Execution Time vs. Number of Processes
# --------------------------------------------------

plt.figure()

for n in problem_sizes:
    p_values = sorted(data[n].keys())

    times = [
        data[n][p]["execution_time"]
        for p in p_values
    ]

    plt.plot(
        p_values,
        times,
        marker="o",
        linewidth=2,
        label=f"n = {n:,}"
    )

plt.title("Execution Time vs. Number of Processes")
plt.xlabel("Number of Processes (p)")
plt.ylabel("Execution Time (seconds)")
plt.xticks(process_counts)
plt.legend(title="Problem Size")
plt.tight_layout()

plt.savefig(
    f"{OUTPUT_DIR}/execution_time.png",
    dpi=300
)
plt.close()


# --------------------------------------------------
# 2. Speedup vs. Number of Processes
# --------------------------------------------------

plt.figure()

for n in problem_sizes:
    p_values = sorted(data[n].keys())

    speedups = [
        data[n][p]["speedup"]
        for p in p_values
    ]

    plt.plot(
        p_values,
        speedups,
        marker="o",
        linewidth=2,
        label=f"n = {n:,}"
    )

# Ideal linear speedup
plt.plot(
    process_counts,
    process_counts,
    linestyle="--",
    color="black",
    linewidth=2,
    label="Ideal Linear Speedup"
)

plt.title("Speedup vs. Number of Processes")
plt.xlabel("Number of Processes (p)")
plt.ylabel("Speedup (times)")
plt.xticks(process_counts)
plt.legend()
plt.tight_layout()

plt.savefig(
    f"{OUTPUT_DIR}/speedup.png",
    dpi=300
)
plt.close()


# --------------------------------------------------
# 3. Efficiency vs. Number of Processes
# --------------------------------------------------

plt.figure()

for n in problem_sizes:
    p_values = sorted(data[n].keys())

    efficiencies = [
        data[n][p]["efficiency"] * 100
        for p in p_values
    ]

    plt.plot(
        p_values,
        efficiencies,
        marker="o",
        linewidth=2,
        label=f"n = {n:,}"
    )

plt.title("Parallel Efficiency vs. Number of Processes")
plt.xlabel("Number of Processes (p)")
plt.ylabel("Efficiency (percent)")
plt.xticks(process_counts)
plt.legend(title="Problem Size")
plt.tight_layout()

plt.savefig(
    f"{OUTPUT_DIR}/efficiency.png",
    dpi=300
)
plt.close()


# --------------------------------------------------
# 4. Total Overhead vs. Number of Processes
# --------------------------------------------------

plt.figure()

for n in problem_sizes:
    p_values = sorted(data[n].keys())

    overheads = [
        data[n][p]["overhead"]
        for p in p_values
    ]

    plt.plot(
        p_values,
        overheads,
        marker="o",
        linewidth=2,
        label=f"n = {n:,}"
    )

plt.title("Total Parallel Overhead vs. Number of Processes")
plt.xlabel("Number of Processes (p)")
plt.ylabel("Total Overhead (seconds)")
plt.xticks(process_counts)
plt.legend(title="Problem Size")
plt.tight_layout()

plt.savefig(
    f"{OUTPUT_DIR}/overhead.png",
    dpi=300
)
plt.close()


# --------------------------------------------------
# 5. Dashboard with All Four Plots
# --------------------------------------------------

fig, axes = plt.subplots(
    2, 2,
    figsize=(15, 10)
)

# Dashboard: Execution Time
for n in problem_sizes:
    p_values = sorted(data[n].keys())

    axes[0, 0].plot(
        p_values,
        [data[n][p]["execution_time"] for p in p_values],
        marker="o",
        label=f"n = {n:,}"
    )

axes[0, 0].set_title("Execution Time vs. Processes")
axes[0, 0].set_xlabel("Number of Processes (p)")
axes[0, 0].set_ylabel("Execution Time (seconds)")
axes[0, 0].set_xticks(process_counts)
axes[0, 0].legend(fontsize=8)


# Dashboard: Speedup
for n in problem_sizes:
    p_values = sorted(data[n].keys())

    axes[0, 1].plot(
        p_values,
        [data[n][p]["speedup"] for p in p_values],
        marker="o",
        label=f"n = {n:,}"
    )

axes[0, 1].plot(
    process_counts,
    process_counts,
    "k--",
    label="Ideal Linear Speedup"
)

axes[0, 1].set_title("Speedup vs. Processes")
axes[0, 1].set_xlabel("Number of Processes (p)")
axes[0, 1].set_ylabel("Speedup (times)")
axes[0, 1].set_xticks(process_counts)
axes[0, 1].legend(fontsize=8)


# Dashboard: Efficiency
for n in problem_sizes:
    p_values = sorted(data[n].keys())

    axes[1, 0].plot(
        p_values,
        [data[n][p]["efficiency"] * 100 for p in p_values],
        marker="o",
        label=f"n = {n:,}"
    )

axes[1, 0].set_title("Efficiency vs. Processes")
axes[1, 0].set_xlabel("Number of Processes (p)")
axes[1, 0].set_ylabel("Efficiency (percent)")
axes[1, 0].set_xticks(process_counts)
axes[1, 0].legend(fontsize=8)


# Dashboard: Overhead
for n in problem_sizes:
    p_values = sorted(data[n].keys())

    axes[1, 1].plot(
        p_values,
        [data[n][p]["overhead"] for p in p_values],
        marker="o",
        label=f"n = {n:,}"
    )

axes[1, 1].set_title("Total Overhead vs. Processes")
axes[1, 1].set_xlabel("Number of Processes (p)")
axes[1, 1].set_ylabel("Total Overhead (seconds)")
axes[1, 1].set_xticks(process_counts)
axes[1, 1].legend(fontsize=8)


# Dashboard formatting
fig.suptitle(
    "Question 3 - Parallel Performance Dashboard",
    fontsize=16,
    fontweight="bold"
)

fig.tight_layout(rect=[0, 0, 1, 0.96])

fig.savefig(
    f"{OUTPUT_DIR}/dashboard.png",
    dpi=300
)

plt.close(fig)

print("\nAll Question 3 plots generated successfully!")

print(f"Output directory: {OUTPUT_DIR}")

for filename in [
    "execution_time.png",
    "speedup.png",
    "efficiency.png",
    "overhead.png",
    "dashboard.png"
]:
    print(f" - {filename}")
