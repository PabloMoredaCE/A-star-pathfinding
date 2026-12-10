from pathlib import Path
import csv
import re
import math

import matplotlib.pyplot as plt
import numpy as np


ROOT = Path(__file__).resolve().parent
OUTPUT = ROOT / "plots"

TIMEOUT_MS = 120_000

VERSIONS = {
  "V1 - Vector": "baseline.csv",
  "V2 - Hash lookup": "hash_lookup.csv",
  "V3 - Priority queue": "priority_queue.csv",
  "V4 - Generic A*": "generic_astar.csv",
}

COLORS = [
  "#0c0a98",
  "#00a0b0",
  "#fefe63",
  "#cc2a36",
]

SIZES = [10, 50, 100, 250, 500, 1000]

LABELS = [f"{size}×{size}" for size in SIZES]


plt.rcParams.update({
  "figure.figsize": (11, 6),
  "figure.dpi": 120,
  "font.size": 11,
  "axes.titlesize": 17,
  "axes.titleweight": "bold",
  "axes.labelsize": 12,
  "axes.spines.top": False,
  "axes.spines.right": False,
  "axes.axisbelow": True,
  "legend.frameon": False,
})


def read_benchmark(filename):
  results = {}

  with (ROOT / filename).open(newline="") as file:
    reader = csv.DictReader(file)

    for row in reader:
        size = int(re.search(r"(\d+)x\d+", row["environment"])[1])

        results[size] = {
          "time": float(row["median_time_ms"]),
          "memory": float(row["peak_memory_kib"]) / 1024,
          "expanded": int(row["expanded"]),
          "generated": int(row["generated"]),
          "cost": int(row["cost"]),
        }

  return results


def load_benchmarks():
  return {
    version: read_benchmark(filename)
    for version, filename in VERSIONS.items()
  }


def save_plot(fig, name):
  OUTPUT.mkdir(parents=True, exist_ok=True)

  fig.tight_layout()

  fig.savefig(OUTPUT / f"{name}.png", dpi=300, bbox_inches="tight",)

  fig.savefig(OUTPUT / f"{name}.svg", bbox_inches="tight",)

  plt.close(fig)

  print(f"Generated: {name}.png and {name}.svg")


def plot_execution_time(data):
  fig, ax = plt.subplots()

  x = np.arange(len(SIZES))

  for (version, results), color in zip(data.items(), COLORS):
    times = [results[size]["time"] if size in results else math.nan for size in SIZES]

    ax.plot(
      x,
      times,
      marker="o",
      linewidth=2.5,
      markersize=7,
      color=color,
      label=version,
    )

  # Baseline timed out on the largest environment.
  if 1000 not in data["V1 - Vector"]:
    ax.scatter(
      x[-1],
      TIMEOUT_MS,
      marker="^",
      s=100,
      facecolors="none",
      edgecolors=COLORS[0],
      linewidths=2,
    )

    ax.annotate(
      "Timeout (120 s wall-clock limit)",
      xy=(x[-1], TIMEOUT_MS),
      xytext=(-10, 15),
      textcoords="offset points",
      ha="right",
      color="000000",
      fontsize=10,
    )

  ax.set_yscale("log")

  ax.set_title("A* Execution Time Comparison", loc="left", pad=28)
  ax.text(
    0,
    1.02,
    "Median of five executions | Logarithmic scale",
    transform=ax.transAxes,
    fontsize=10,
    fontweight="normal",
    color="black",
    ha="left",
    va="bottom",
  )
  ax.set_xlabel("Grid dimensions")
  ax.set_ylabel("Median search time (ms)")

  ax.set_xticks(x, LABELS)

  ax.grid(axis="y", alpha=0.2, which="major")
  ax.grid(axis="y", alpha=0.05, which="minor")
  ax.legend()

  save_plot(fig, "execution_time")


def plot_peak_memory(data):
  fig, ax = plt.subplots()

  x = np.arange(len(SIZES))
  width = 0.19

  for i, ((version, results), color) in enumerate(
    zip(data.items(), COLORS)
  ):
    memory = [results[size]["memory"] if size in results else math.nan for size in SIZES]

    ax.bar(x + (i - 1.5) * width, memory, width, label=version, color=color,)

  ax.set_title("Peak Process Memory Comparison", loc="left")
  ax.set_xlabel("Grid dimensions")
  ax.set_ylabel("Peak process memory (MiB)")

  ax.set_xticks(x, LABELS)

  ax.grid(axis="y", alpha=0.2)
  ax.legend()

  save_plot(fig, "peak_memory")


def plot_speedup(data):
  baseline = data["V1 - Vector"]
  generic = data["V4 - Generic A*"]

  sizes = [size for size in SIZES if size in baseline and size in generic]

  speedups = [baseline[size]["time"] / generic[size]["time"] for size in sizes]

  fig, ax = plt.subplots()

  bars = ax.bar(
    [f"{size}×{size}" for size in sizes],
    speedups,
    color=COLORS[1],
    width=0.6,
  )

  ax.bar_label(
    bars,
    labels=[f"{speedup:.2f}×" for speedup in speedups],
    padding=5,
  )

  #ax.axhline(
  #  1,
  #  color=COLORS[0],
  #  linestyle="--",
  #  linewidth=1,
  #)

  ax.set_title("Overall Speedup: V1 vs V4", loc="left")
  ax.set_xlabel("Grid dimensions")
  ax.set_ylabel("Speedup factor")

  ax.set_ylim(0, max(speedups) * 1.15)
  ax.grid(axis="y", alpha=0.2)

  save_plot(fig, "speedup")


def load_heuristics():
  with (ROOT / "heuristic_comparison.csv").open(newline="") as file:
    return list(csv.DictReader(file))


def plot_heuristic_metric(data, key, title, xlabel, filename):
  fig, ax = plt.subplots()

  names = [row["heuristic"] for row in data]
  values = [float(row[key]) for row in data]

  bars = ax.barh(
    names,
    values,
    color=[
      COLORS[1],  # Zero
      COLORS[3],  # Manhattan
      COLORS[2],  # Shortest path
    ],
    height=0.55,
  )

  if key == "time_ms":
    labels = [f"{value:,.2f} ms" for value in values]
  else:
    labels = [f"{int(value):,}" for value in values]

  ax.bar_label(bars, labels=labels, padding=6)

  ax.set_title(title, loc="left", pad=28)

  ax.text(
    0,
    1.02,
    "Advent of Code 2026 - Day 10 | Single-run measurements",
    transform=ax.transAxes,
    fontsize=10,
    fontweight="normal",
    color="000000",
    ha="left",
    va="bottom",
  )

  ax.set_xlabel(xlabel)

  ax.set_xlim(0, max(values) * 1.22)
  ax.invert_yaxis()

  ax.grid(axis="x", alpha=0.2)

  save_plot(fig, filename)

def main():
  benchmarks = load_benchmarks()

  plot_execution_time(benchmarks)
  plot_peak_memory(benchmarks)
  plot_speedup(benchmarks)

  heuristics = load_heuristics()

  plot_heuristic_metric(
    heuristics,
    "time_ms",
    "Impact of Heuristic Selection",
    "Search time (ms)",
    "heuristic_time",
  )

  plot_heuristic_metric(
    heuristics,
    "expanded",
    "Search Space Reduction",
    "Expanded states",
    "heuristic_expanded",
  )


if __name__ == "__main__":
  main()