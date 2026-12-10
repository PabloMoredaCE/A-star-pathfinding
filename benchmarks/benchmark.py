import subprocess
import statistics
import csv
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
EXECUTABLE = ROOT / "build" / "astar"
ENVIRONMENTS = ROOT / "benchmarks" / "environments"

SIZES = [10, 50, 100, 250, 500, 1000]
RUNS = 5
TIMEOUT = 120

OUTPUT = ROOT / "benchmarks" / "priority_queue.csv"


def benchmark(environment):
  times = []
  memory = []
  reference = None

  for run in range(RUNS):
    print(f"  Run {run + 1}/{RUNS}", flush=True)
    result = subprocess.run([
        "/usr/bin/time",
        "-f", "%M",
        str(EXECUTABLE),
        str(environment),
        "/dev/null",
        "/dev/null"
      ],
      capture_output=True,
      text=True,
      timeout=TIMEOUT,
      check=True
    )

    output = result.stdout

    expanded = int(re.search(r"Expanded nodes: (\d+)", output)[1])

    generated = int(re.search(r"Generated nodes: (\d+)", output)[1])
    
    peak = int(re.search(r"Peak open size: (\d+)", output)[1])

    elapsed = float(re.search(r"Execution time: (\S+) ms", output)[1])

    cost = int(re.search(r"Total cost: (\d+)", output)[1])

    current = (expanded, generated, peak, cost)

    if reference is not None and current != reference:
      raise RuntimeError("Inconsistent benchmark results")

    reference = current

    times.append(elapsed)
    memory.append(int(result.stderr.strip()))

  assert len(times) == RUNS
  assert len(memory) == RUNS
  return {
    "environment": environment.stem,
    "expanded": expanded,
    "generated": generated,
    "peak_open": peak,
    "median_time_ms": statistics.median(times),
    "min_time_ms": min(times),
    "max_time_ms": max(times),
    "peak_memory_kib": max(memory),
    "cost": cost
  }


def main():
  fields = [
    "environment",
    "expanded",
    "generated",
    "peak_open",
    "median_time_ms",
    "min_time_ms",
    "max_time_ms",
    "peak_memory_kib",
    "cost"
  ]

  with open(OUTPUT, "w", newline="") as file:
    writer = csv.DictWriter(file, fieldnames=fields)
    writer.writeheader()

    for size in SIZES:
      environment = (ENVIRONMENTS / f"environment_{size}x{size}.txt")

      print(f"Benchmarking {size}x{size}...", flush=True)

      try:
        result = benchmark(environment)

        writer.writerow(result)
        file.flush()

        print(result)

      except subprocess.TimeoutExpired:
        print(f"Timeout: {size}x{size}")

      except subprocess.CalledProcessError:
        print(f"Execution failed: {size}x{size}")


if __name__ == "__main__":
  main()