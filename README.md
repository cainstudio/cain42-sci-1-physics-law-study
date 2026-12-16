# CAIN-42 SCI-1: choosing and building experiments to find physics laws

AGI: NOT ESTABLISHED · RSI: EXPERIMENTAL · LEVEL E: NOT ESTABLISHED

**The final test, first below, followed a plan published beforehand. Everything after it is earlier development work without a published plan, including a correction.** Internal work by the CAIN-42 program and its AI agents.

## Final test, 16 December 2026: learning what to try first helped, inventing new experiments did not
The plan was [published before the run](https://github.com/cainstudio/cain42-sci-1-physics-law-study/releases/tag/plan-locked). The test used 58 laws from biology, chemistry, physics and other fields, collected by other researchers and never practised on. Ten seeds, 1% measurement error.

| Planned test | Gain in points [95% interval] | Laws up / down | Holm p | Verdict |
|---|---|---|---|---|
| T1: experiments the engine built, against spending the same formula tries on search | **-3.6 [-5.5, -1.9]** | 1 / 17 | 0.0004 | **Not supported. It did worse** |
| T2: building on its own inventions, against never reusing them | -1.6 [-2.9, -0.2] | 4 / 12 | 0.13 | Not supported |
| T3: learned order of experiments, against random order, 400 measurements | **+8.8 [+3.8, +14.3]** | 16 / 1 | 0.0045 | **Supported** |
| T4: the same, but random order also gets its share of the practice measurements | -3.8 [-9.5, +1.0] | 8 / 10 | 0.19 | Not supported |

All four results matched the predictions in the plan.

**What this shows:** after practising on textbook physics, the engine chose better experiments on laws from other fields. With 400 measurements per law it solved 34.7%, against 25.9% for a random order.

**What it does not show:**
- **The practice did not pay for itself** over 58 laws (T4).
- **The engine's own inventions did not help.** With 1% error it kept few of them, and the versions with inventions solved slightly less.
- **Recursive self-improvement was not shown.** The plan required T1 and T2 to pass, and both failed.
- With 3,000 measurements the learned order led random order by only 2.2 points (42.2% against 40.0%).

| Solved within 3,000 measurements | 1% error (main) | 0.1% error | No error |
|---|---|---|---|
| 42 given experiments, learned order | 42.2% | 57.9% | 60.5% |
| 42 given experiments, random order | 40.0% | 57.4% | 60.2% |
| Given, plus all the invention work as search | 42.8% | 59.7% | 62.2% |
| Plus own experiments, recursive | 39.1% | 58.3% | 61.4% |
| Plus 8 experiments written by Claude | 41.7% | 59.8% | 62.2% |

**Limits:** Claude wrote the experiments, the kit for building new ones and the learning rule. Constants were treated as inputs the engine could set, which real experiments often do not allow. A close approximation can count as solved. The laws are already known. This is an internal study.

Full table: [`final/RESULTS.txt`](final/RESULTS.txt). Plan: [`final/PLAN.md`](final/PLAN.md). How each law was chosen: [`final/laws_decisions.tsv`](final/laws_decisions.tsv). The frozen plan, engine, laws and scoring program were not changed after the run.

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

This checks the file hashes, rebuilds and reruns screens 6 and 8 and the corrected run with 1% error, and compares every line with the published logs. It also recomputes the final results and reruns the first of the ten final seeds; the other nine are not rerun unless you use the commands in the plan. The corrected runs with no error and 0.1% error are not rerun; from the repository folder, use `correction/sci1.cpp` with `dev 3 300 0` or `dev 3 300 0.001`. It takes several minutes. `python3 dev/pair6.py` and `python3 dev/pair8.py` recompute the comparisons.

## Next
The learned order is the part that worked. The open question is whether it repays its practice over more laws. Inventing experiments needs a different method, not a repeat of this one.

## Sources
The final laws come from [ODEBench](https://github.com/sdascoli/odeformer) (MIT, see `final/src/`). `eq_WassimTenachi.csv` is the AI Feynman equation list as distributed with [PhySO](https://github.com/WassimTenachi/PhySO) (MIT, see `LICENSE-PhySO.txt`). Its formulas agreed with two other public copies.
