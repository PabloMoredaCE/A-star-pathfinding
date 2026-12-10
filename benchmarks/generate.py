import random
from pathlib import Path

SIZES = [10, 50, 100, 250, 500, 1000]
SEED = 42

OUTPUT_DIR = Path(__file__).parent / "environments"

def generate_environment(rows, cols, seed):
    rng = random.Random(seed)

    grid = [
        rng.choices(
            [-1, 2, 5, 8],
            weights=[20, 40, 25, 15],
            k=cols
        )
        for _ in range(rows)
    ]

    # Guarantee a reachable path
    row, col = 0, 0

    while row < rows - 1 or col < cols - 1:
        grid[row][col] = rng.choice([2, 5, 8])

        if row == rows - 1:
            col += 1
        elif col == cols - 1:
            row += 1
        elif rng.choice([True, False]):
            row += 1
        else:
            col += 1

    # Initial and final positions
    grid[0][0] = 0
    grid[rows - 1][cols - 1] = 10

    return grid


def save_environment(grid, filename):
    with open(filename, "w") as file:
        for row in grid:
            file.write(" ".join(map(str, row)) + "\n")


def main():
    OUTPUT_DIR.mkdir(parents=True, exist_ok=True)

    for size in SIZES:
        grid = generate_environment(size, size, SEED)

        filename = OUTPUT_DIR / f"environment_{size}x{size}.txt"

        save_environment(grid, filename)

        print(f"Generated: {filename.name}")


if __name__ == "__main__":
    main()