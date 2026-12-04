#!/usr/bin/env python3


import subprocess
import sys
from pathlib import Path


def main() -> int:
    if len(sys.argv) != 2 or not sys.argv[1].isdigit():
        raise SystemExit(f"usage: {Path(sys.argv[0]).name} DAY")

    day = int(sys.argv[1])
    if not 1 <= day <= 25:
        raise SystemExit("day must be between 1 and 25")

    if not (Path("meson.build").exists() and Path("Makefile").exists()):
        raise SystemExit("current directory is not a valid project root")

    try:
        print("> make debug")
        subprocess.run(["make", "debug"], check=True)
    except subprocess.CalledProcessError as e:
        raise SystemExit(f"make debug failed with exit code {e.returncode}")

    print("================================")

    try:
        print(f"> ./build/src/day{day}/day{day} ./src/day{day}/input.txt")
        subprocess.run(
            [f"./build/src/day{day}/day{day}", f"./src/day{day}/input.txt"],
            check=True,
        )
    except subprocess.CalledProcessError as e:
        raise SystemExit(
            f"./build/src/day{day}/day{day} failed with exit code {e.returncode}"
        )

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
