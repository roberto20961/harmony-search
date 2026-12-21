"""Compare the three algorithms from the mean errors in results/errors.csv."""
import argparse
from itertools import combinations
from pathlib import Path

import matplotlib.pyplot as plt
import pandas as pd
from scipy.stats import wilcoxon

ROOT = Path(__file__).resolve().parent
RESULTS = ROOT / "results"
ALGORITHMS = {"hs": "HS", "hssw": "HSSW", "ihs": "IHS"}
COLORS = {"hs": "#257de0", "hssw": "#f47230", "ihs": "#00b894"}
DIMENSIONS = [10, 30, 50]
FUNCTIONS = [f"F{i:02d}" for i in range(1, 31)]


def collect():
    """Average the raw files written by ./build/main and update errors.csv."""
    path = RESULTS / "errors.csv"
    old = pd.read_csv(path).set_index(["algorithm", "dimension", "milestone"])
    for algorithm in ALGORITHMS:
        files = sorted((ROOT / f"results_{algorithm}").glob("results_*.txt"))
        if not files:
            continue
        raw = pd.concat(pd.read_csv(file) for file in files)
        raw["funcid"] = raw["funcid"].map("F{:02d}".format)
        new = raw.pivot_table(index=["dim", "milestone"], columns="funcid", values="error")
        for (dim, milestone), row in new.iterrows():
            old.loc[(algorithm, dim, milestone), row.index] = row.values
    old.reset_index().to_csv(path, index=False)


def holm(p_values):
    """Holm correction for several comparisons."""
    order = sorted(range(len(p_values)), key=lambda i: p_values[i])
    adjusted, highest = [0.0] * len(p_values), 0.0
    for rank, i in enumerate(order):
        highest = max(highest, min(1.0, (len(p_values) - rank) * p_values[i]))
        adjusted[i] = highest
    return adjusted


def compare(final, dimension):
    """Print wins and pairwise Wilcoxon tests over the 30 functions."""
    errors = pd.DataFrame({a: final.loc[(a, dimension)] for a in ALGORITHMS})
    best = errors.eq(errors.min(axis=1), axis=0)
    wins = best[best.sum(axis=1) == 1].sum()
    print(f"\nDimension {dimension}")
    print("  wins:", ", ".join(f"{ALGORITHMS[a]} {wins[a]}" for a in ALGORITHMS),
          f"(ties: {(best.sum(axis=1) > 1).sum()})")

    pairs = list(combinations(ALGORITHMS, 2))
    adjusted = holm([wilcoxon(errors[a], errors[b]).pvalue for a, b in pairs])
    for (a, b), p in zip(pairs, adjusted):
        better = a if (errors[a] < errors[b]).sum() > (errors[b] < errors[a]).sum() else b
        verdict = f"{ALGORITHMS[better]} is better" if p < 0.05 else "no significant difference"
        print(f"  {ALGORITHMS[a]} vs {ALGORITHMS[b]}: p = {p:.4f}, {verdict}")


def save_final_errors(final, path):
    """Write the final error of every function as Markdown tables."""
    lines = ["# Final mean error", "", "Mean of 10 runs. Lower is better; the best value is in bold."]
    for dimension in DIMENSIONS:
        lines += ["", f"## Dimension {dimension}", "", "| Function | HS | HSSW | IHS |", "|---|---|---|---|"]
        for function in FUNCTIONS:
            values = [final.loc[(a, dimension), function] for a in ALGORITHMS]
            cells = [f"**{v:.2e}**" if v == min(values) else f"{v:.2e}" for v in values]
            lines.append(f"| {function} | " + " | ".join(cells) + " |")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")


def plot_convergence(errors, path, dimension=30):
    """Plot the mean error along the run for four representative functions."""
    titles = {"F01": "F1 (unimodal)", "F07": "F7 (multimodal)", "F12": "F12 (hybrid)", "F18": "F18 (hybrid)"}
    fig, axes = plt.subplots(2, 2, figsize=(9, 6), sharex=True)
    for ax, (function, title) in zip(axes.flat, titles.items()):
        for algorithm, label in ALGORITHMS.items():
            run = errors.loc[(algorithm, dimension)]
            ax.plot(run.index, run[function], label=label, color=COLORS[algorithm], linewidth=2)
        ax.set_title(title, loc="left", fontsize=11)
        ax.set_yscale("log")
        ax.grid(axis="y", color="#e5e5e5", linewidth=0.8)
        ax.spines[["top", "right"]].set_visible(False)
    for ax in axes[1]:
        ax.set_xlabel("Evaluations used (%)")
    for ax in axes[:, 0]:
        ax.set_ylabel("Mean error (log scale)")
    fig.legend(*axes[0, 0].get_legend_handles_labels(), loc="upper right", ncols=3, frameon=False)
    fig.suptitle(f"Convergence in dimension {dimension}", x=0.02, ha="left")
    fig.tight_layout()
    fig.savefig(path, dpi=150)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--collect", action="store_true", help="first read the results_*/ folders")
    if parser.parse_args().collect:
        collect()

    errors = pd.read_csv(RESULTS / "errors.csv").set_index(["algorithm", "dimension", "milestone"]).sort_index()
    final = errors.xs(100, level="milestone")
    for dimension in DIMENSIONS:
        compare(final, dimension)
    save_final_errors(final, RESULTS / "final_errors.md")
    plot_convergence(errors, RESULTS / "convergence.png")
