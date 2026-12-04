"""Plot subject attendance from the CSV exported by the C program."""
import argparse
import csv
import sys
from dataclasses import dataclass
from pathlib import Path
from textwrap import fill

TARGET = 75
PRESENT = "#22735e"
ABSENT = "#bf5845"


@dataclass
class Subject:
    name: str
    attended: int
    total: int

    @property
    def percent(self):
        return 100 * self.attended / self.total


def load_subjects(path):
    subjects = []
    with path.open(encoding="utf-8-sig", newline="") as source:
        reader = csv.DictReader(source, strict=True)
        required = {"name", "attended", "total"}
        if not required.issubset(reader.fieldnames or []):
            raise ValueError("CSV must include name, attended and total columns.")
        for row in reader:
            name = (row["name"] or "").strip()
            try:
                attended = int(row["attended"] or "")
                total = int(row["total"] or "")
                if not name or total <= 0 or not 0 <= attended <= total:
                    raise ValueError
            except ValueError:
                print(f"Skipping invalid attendance on line {reader.line_num}.", file=sys.stderr)
                continue
            subjects.append(Subject(name, attended, total))
    if not subjects:
        raise ValueError("No valid subjects to plot.")
    return subjects


def show_bar_chart(plt, subjects):
    fig, ax = plt.subplots(figsize=(9, max(4, len(subjects) * 0.55 + 2)))
    rates = [s.percent for s in subjects]
    bars = ax.barh(range(len(subjects)), rates,
                   color=[PRESENT if p >= TARGET else ABSENT for p in rates])
    ax.bar_label(bars, labels=[f"{p:.1f}%" for p in rates], padding=4)
    ax.set_yticks(range(len(subjects)), labels=[fill(s.name, 24) for s in subjects])
    ax.invert_yaxis()
    ax.axvline(TARGET, color="#444444", linestyle="--", label="75% target")
    ax.set(xlim=(0, 115), xticks=range(0, 101, 25),
           xlabel="Attendance (%)", title="Attendance by subject")
    ax.legend(loc="lower right", bbox_to_anchor=(1, 1))
    fig.tight_layout()


def show_pie_charts(plt, subjects):
    cols = min(3, len(subjects))
    rows = (len(subjects) + cols - 1) // cols
    fig, axes = plt.subplots(rows, cols, squeeze=False,
                             figsize=(3.5 * cols, 3.2 * rows + 0.8))
    for ax, subject in zip(axes.flat, subjects):
        missed = subject.total - subject.attended
        ax.pie([subject.attended, missed], colors=[PRESENT, ABSENT], startangle=90,
               wedgeprops={"width": 0.32, "edgecolor": "white"})
        ax.text(0, 0, f"{subject.percent:.1f}%", ha="center", va="center", fontsize=14)
        ax.set_title(fill(subject.name, 25))
        ax.set_xlabel(f"Present {subject.attended}  /  Absent {missed}")
    for ax in list(axes.flat)[len(subjects):]:
        ax.set_visible(False)
    fig.suptitle("Present and absent classes")
    fig.tight_layout()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("path", nargs="?", type=Path, default=Path("subjects.csv"))
    path = parser.parse_args().path
    try:
        subjects = load_subjects(path)
    except (OSError, ValueError, csv.Error) as error:
        print(f"{path}: {error}", file=sys.stderr)
        return 1
    try:
        import matplotlib.pyplot as plt
    except ModuleNotFoundError as error:
        print(f"{error}. Install matplotlib as described in the README.", file=sys.stderr)
        return 1
    show_bar_chart(plt, subjects)
    show_pie_charts(plt, subjects)
    plt.show()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
