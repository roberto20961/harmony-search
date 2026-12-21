# Harmony Search on the CEC2017 benchmark

Harmony Search, a population-based optimization algorithm, implemented in C++ along with a hybrid and an adaptive version, and compared on the 30 functions of the CEC2017 benchmark in 10, 30 and 50 dimensions.

**Main result:** letting two parameters change during the run (IHS) clearly improves the algorithm in 30 and 50 dimensions. Adding a local search (HSSW) does not produce a significant improvement.

![Convergence of the three algorithms in dimension 30](results/convergence.png)

## What it does

- Implements three algorithms: Harmony Search (HS), a hybrid with Solis-Wets local search (HSSW) and Improved Harmony Search (IHS).
- Runs each one on 30 functions, 3 dimensions and 10 seeds, with the same budget of evaluations.
- Compares them with wins per function and Wilcoxon tests, and plots their convergence.

## How it works

Harmony Search is inspired by musicians improvising. It keeps a memory with 50 solutions and builds a new one variable by variable, choosing one of three options:

| Option | Probability | Purpose |
|---|---|---|
| Copy the value from a solution in memory | 95% (HMCR) | Reuse what works |
| After copying, adjust it slightly | 30% of the copies (PAR) | Refine |
| Generate a random value | 5% | Explore |

If the new solution is better than the worst one in memory, it takes its place.

- **HSSW:** every 50 new solutions, a Solis-Wets local search refines a random solution from the memory for up to 50 evaluations.
- **IHS:** PAR grows from 0.1 to 0.5 and the size of the adjustment shrinks from 5 to 0.01. The search starts by exploring and ends by refining.

## Design decisions

- **Same budget for all.** Each run has 10,000 evaluations per dimension, and the local search spends from that same budget. Otherwise the hybrid would have an advantage.
- **Local search on a random solution, not on the best one.** In preliminary tests, always refining the best one led to premature convergence on multimodal functions.
- **`double` for the fitness.** Errors go from almost 0 to 10^22, and `float` lost precision.
- **Fixed seeds.** The three algorithms use the same 10 seeds, and the results can be reproduced exactly.

## Results

**Wins:** functions in which each algorithm has the lowest mean error. There is one tie in dimension 10.

| Dimension | HS | HSSW | IHS |
|---|---|---|---|
| 10 | 8 | **16** | 5 |
| 30 | 4 | 7 | **19** |
| 50 | 5 | 4 | **21** |

**Statistical test:** Wilcoxon signed-rank test over the 30 functions, with Holm correction.

| Dimension | HS vs HSSW | HS vs IHS | HSSW vs IHS |
|---|---|---|---|
| 10 | No difference (p = 0.46) | No difference (p = 0.46) | HSSW better (p = 0.017) |
| 30 | No difference (p = 0.63) | **IHS better** (p = 0.028) | **IHS better** (p = 0.028) |
| 50 | No difference (p = 0.53) | **IHS better** (p = 0.004) | **IHS better** (p = 0.004) |

- **IHS is the best option in 30 and 50 dimensions.** A fixed adjustment is either too large to refine or too small to explore, and shrinking it avoids the choice.
- **The hybrid does not significantly improve on HS.** It wins on more functions in dimension 10, but the difference is not significant. In higher dimensions it falls behind IHS.

**Against other algorithms:** position among 15 algorithms on [tacolab.org](https://tacolab.org), each one compared with 14 reference algorithms from the CEC2017 competition (June 2026).

| Dimension | HS | HSSW | IHS |
|---|---|---|---|
| 10 | 12th | 12th | 12th |
| 30 | 9th | 9th | **6th** |
| 50 | 9th | 7th | **6th** |

The error of every function is in [`results/final_errors.md`](results/final_errors.md).

## How to run it

Tested on Ubuntu 24.04. The benchmark is not included: `setup.sh` downloads it.

```bash
git clone https://github.com/roberto20961/harmony-search.git
cd harmony-search
bash setup.sh
cmake -S . -B build
cmake --build build

./build/main ihs 10     # algorithm: random | hs | hssw | ihs, dimension: 10 | 30 | 50
```

To repeat the analysis from the saved results:

```bash
pip install -r requirements.txt
python3 analyze.py
```

Use `python3 analyze.py --collect` to update the results with your own runs. Delete the `results_*/` folders before repeating a run, because the benchmark appends to its files.

## Structure

```
├── main.cpp         runs one algorithm on the whole benchmark
├── src/, inc/       HS, HSSW, IHS, random search and benchmark wrapper
├── common/          course template: problem, solution and random numbers
├── analyze.py       wins, statistical tests, tables and plot
├── setup.sh         downloads the benchmark
└── results/         mean errors, tables and plot
```

## Limitations

- **The parameters were tuned on the same functions used for the comparison.** Those of the local search were tuned in dimension 10, which may favor HSSW there.
- **10 runs per function.** The competition asks for 51.
- **Only the mean errors are saved,** so the tests compare functions, not individual runs.
- **Function 2 is known to be numerically unstable** and is often left out. Removing it does not change the conclusions.
- **Far from the state of the art.** The best algorithms of the competition get much lower errors.

## Credits

This project was my final assignment for the Metaheuristics course at the University of Granada (2025/26), done individually. The statistical tests were added later.

- **Mine:** the three algorithms, the benchmark wrapper, the experiments and the analysis.
- **Course material:** the [`common/`](common) template, by [Daniel Molina](https://github.com/dmolina/template_mh) (GPL-3.0). I changed the fitness type to `double`. The Solis-Wets search is adapted from the example in his [benchmark repository](https://github.com/dmolina/cec2017real), which `setup.sh` downloads.
- **Algorithms:** Harmony Search (Geem et al., 2001), Improved Harmony Search (Mahdavi et al., 2007) and Solis-Wets (Solis and Wets, 1981).

Licensed under [GPL-3.0](LICENSE), like the course template.
