#!/usr/bin/env python3
"""Create a new Advent of Code day folder."""

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "src"
TEMPLATES = Path(__file__).resolve().parent / "templates"


def register(day: int) -> None:
    index = SRC / "meson.build"
    lines = index.read_text().splitlines()

    try:
        start = lines.index("# days-start")
        end = lines.index("# days-end")
    except ValueError:
        raise SystemExit("src/meson.build is missing the day markers")

    days = set()
    for line in lines[start + 1 : end]:
        match = re.fullmatch(r"subdir\('day(\d+)'\)", line.strip())
        if match:
            days.add(int(match.group(1)))

    days.add(day)
    lines[start + 1 : end] = [f"subdir('day{number}')" for number in sorted(days)]
    index.write_text("\n".join(lines) + "\n")


def main() -> int:
    if len(sys.argv) != 2 or not sys.argv[1].isdigit():
        raise SystemExit(f"usage: {Path(sys.argv[0]).name} DAY")

    day = int(sys.argv[1])
    if not 1 <= day <= 25:
        raise SystemExit("day must be between 1 and 25")

    directory = SRC / f"day{day}"
    directory.mkdir(parents=True, exist_ok=True)

    for name in ("main.cpp", "part1.cpp", "part2.cpp"):
        target = directory / name
        if target.exists():
            continue
        template = (TEMPLATES / f"{name}.in").read_text()
        target.write_text(template.replace("{{DAY}}", str(day)).replace("{{YEAR}}", "2026"))
        print(f"create {target.relative_to(ROOT)}")

    target = directory / "meson.build"
    if not target.exists():
        target.write_text(
            f"executable('day{day}', 'main.cpp', 'part1.cpp', 'part2.cpp')\n"
        )
        print(f"create {target.relative_to(ROOT)}")

    (directory / "input.txt").touch(exist_ok=True)
    (directory / "sample.txt").touch(exist_ok=True)

    register(day)
    print(f"\nday {day} ready in {directory.relative_to(ROOT)}")
    print(f"  meson compile -C build")
    print(f"  ./build/src/day{day}/day{day} src/day{day}/input.txt")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
