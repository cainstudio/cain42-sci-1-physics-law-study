# CAIN-42 SCI-1: choosing and building experiments to find physics laws

AGI: NOT ESTABLISHED · RSI: EXPERIMENTAL · LEVEL E: NOT ESTABLISHED

**Development study, 16 December 2026. The plan was not published beforehand, and no final test on untouched laws has been run.** Internal work by the CAIN-42 program and its AI agents.

## Final test: plan locked, result pending
The plan for one final test on 58 laws never used in development is in [`final/PLAN.md`](final/PLAN.md). It was published before the run. The result will be added here either way.

## CORRECTION, 16 December 2026: the gains below are overstated
**A flaw in the engine held back the given experiments.** When it split a law into a sum, it fitted each piece with a multiplier but no constant, so many sums could not be solved. Some of the experiments the engine "built" were making up for this omission. Claude wrote the flaw, and found it while adding measurement errors. The original figures still reproduce, but they should not be used as evidence of the size of the gain.

Claude fixed this, doubled the points per fit from 16 to 32, and reran the same 79 laws with three seeds, with no measurement error, a 0.1% error and a 1% error. Percent solved within 3,000 measurements:

| Tools | As first published | Corrected, no error | Corrected, 0.1% error | Corrected, 1% error |
|---|---|---|---|---|
| 42 given tools, learned order | 71.3% | 75.9% | 74.3% | 68.4% |
| 42 given tools, random order | not run | 76.4% | 74.7% | 64.6% |
| Given tools, all invention work as extra search | 72.2% | 76.8% | 74.7% | 68.4% |
| Plus own tools, one generation | 73.8% | 78.5% | 74.7% | 67.9% |
| Plus own tools, three generations, no reuse | 74.7% | 78.5% | 69.2% | 68.4% |
| Plus own tools, three generations, recursive | 75.5% | 78.5% | 75.1% | 67.9% |
| Plus 8 tools written by Claude | 76.4% | 81.0% | 76.4% | 67.9% |

- **Building experiments: no reliable gain.** Own tools minus given tools is +2.5 points [0.0, +6.3] without error (two laws), +0.8 [-2.1, +4.2] with 0.1% error, and **-0.4 [-2.1, +0.8] with 1% error**.
- **Recursion: no gain without error.** It scored the same as no reuse. With 0.1% error it beat no reuse by 5.9 points, but only because the no-reuse version fell below the given tools: some of its inventions did harm.
- **Choosing experiments: it depends on the budget.** Within 400 measurements, the learned order beat random by 8.9, 7.6 and 8.9 points at the three error levels. Within 200 it was not clearly better without error (+5.5 [-2.5, +13.9]) and was **17.7 and 13.5 points worse** with 0.1% and 1% error. Given plenty of measurements, random order does as well at the two lower error levels; at 1% it solved 64.6% against 68.4%. These runs do not charge for practice.

Intervals resample laws and are not corrected for multiple comparisons. Code, logs and comparisons are in [`correction/`](correction/); `python3 pair9.py dev3_0.log dev3_0.001.log dev3_0.01.log`, run there, recomputes them.

## Result as first published
The task is to recover 79 published physics laws from measurements alone. The engine practises on one part of a textbook, never seeing a formula, and is tested on the other part. A law counts only if the whole rebuilt formula matches 100 new points.

1. **The engine learned which experiments to try first.** With at most 200 measurements per law it solved 67.9%, against 49.8% for a random order.
2. **The engine built new experiments from a kit of steps, and they cracked laws that its given tools could not.** It solved 75.5%, against 71.3% with the given tools. That gain comes from only **four laws**, so it is suggestive, not proven (sign test p = 0.125).
3. **Building on its own earlier tools has not been shown to help.** The recursive version beat a version that never reused its own tools by 0.8 points, from two laws.

### Choosing experiments (screen 6)
| Order of 42 given experiments | Solved within 200 measurements | Within 3,000 |
|---|---|---|
| No experiments | 38.0% | 38.0% |
| Random | 49.8% | 69.2% |
| Written by Claude | 65.8% | 65.8% |
| **Learned, six rounds** | **67.9%** | 68.8% |
| Learned, one round | 67.9% | 68.8% |
| Random, also given the practice measurements | 68.8% | 69.2% |

Learned minus random: +18.1 points, 95% interval [+11.8, +24.9]. Learned minus Claude's order: +2.1 [-0.4, +5.1], not a clear difference. One round did as well as six. Practice did not repay its own measurements.

### Building experiments (screens 7 and 8)
An invention chains steps such as "divide the result by an input" onto an existing experiment. It is kept only if it cracks a practice law the engine was stuck on.

| Tools | Solved within 200 measurements | Within 3,000 |
|---|---|---|
| 42 given tools | 68.4% | 71.3% |
| Plus as many random new tools | 68.4% | 71.3% |
| Given tools, with all the invention work as extra search | 69.2% | 72.2% |
| Plus own tools, one generation | 70.5% | 73.8% |
| Plus own tools, three generations, no reuse | 70.9% | 74.7% |
| **Plus own tools, three generations, recursive** | **65.4%** | **75.5%** |
| Plus 8 tools written by Claude | 69.6% | 76.4% |

| Recursive version minus | Points [95% interval] | Laws up / down |
|---|---|---|
| given tools | +4.2 [+0.4, +9.3] | 4 / 0 |
| given tools with all the invention work | +3.4 [-0.8, +8.4] | 4 / 1 |
| three generations, no reuse | +0.8 [0.0, +2.1] | 2 / 0 |
| Claude's 8 tools | -0.8 [-5.1, +3.4] | 2 / 2 |

The four laws are I.15.1 (relativistic momentum), I.8.14 (distance between two points), II.13.34 (moving charge density) and, in one seed of three, I.27.6 (lens focal length). In several runs the engine built "divide the result by one input, then test whether only a ratio matters". Claude had also written that tool by hand for the comparison. With few measurements, the recursive version did worse than the given tools.

## Limits
- **Claude changed the design after seeing results on these same laws.** It chose the kit of steps knowing that laws like relativistic momentum were unsolved. After a first try showed no gain (`dev/s7_try.log`), it traced five named laws, two of them among the four gained, and raised the search limit. These scores are therefore optimistic.
- The laws are textbook laws, already known. Nothing here is new to science.
- Measurements have no noise, and the engine may set every input exactly.
- Invention costs far more measurements than it saves: about 80,000 to 310,000 per run.
- One textbook, 79 laws, three seeds. Laws with more than four inputs are left out. Intervals resample laws and are not corrected for multiple comparisons.

## Who did what
- **Claude (AI agent):** the search, the 42 experiments, the kit of steps, the learning and keeping rules, the controls and this report. Splitting a law into parts and testing whether only a combination of inputs matters are known ideas from [AI Feynman](https://github.com/SJ001/AI-Feynman) (Udrescu and Tegmark).
- **The engine:** the order of experiments, which steps to combine, which inventions to keep, and the recovered formulas.

## Earlier screens
[SCREENS.md](SCREENS.md) records every screen, including weak ones. In screen 4, lessons from the engine's own finds solved 42 of 79 laws against 31 for direct search, but a short list of preferences written by Claude reached 40. Splitting laws by controlled experiments, a known method, raised the hand-written version from 40 to 54.

## Check it yourself
Needs Linux, `g++` and Python 3. No network.

```
bash verify.sh
```

This checks the file hashes, rebuilds and reruns screens 6 and 8 and the corrected run with 1% error, and compares every line with the published logs. The corrected runs with no error and 0.1% error are not rerun; from the repository folder, use `correction/sci1.cpp` with `dev 3 300 0` or `dev 3 300 0.001`. It takes several minutes. `python3 dev/pair6.py` and `python3 dev/pair8.py` recompute the comparisons.

## Next
Noisy measurements, then one final test with a plan published first, on laws from other sciences that were never used in development.

## Sources
`eq_WassimTenachi.csv` is the AI Feynman equation list as distributed with [PhySO](https://github.com/WassimTenachi/PhySO) (MIT, see `LICENSE-PhySO.txt`). Its formulas agreed with two other public copies.
