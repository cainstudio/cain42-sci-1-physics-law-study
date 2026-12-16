# CAIN-42 SCI-1: choosing and building experiments to find physics laws

AGI: NOT ESTABLISHED · RSI: EXPERIMENTAL · LEVEL E: NOT ESTABLISHED

**Development study, 16 December 2026. The plan was not published beforehand, and no final test on untouched laws has been run.** Internal work by the CAIN-42 program and its AI agents.

## Result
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

This checks the file hashes, rebuilds screens 6 and 8, reruns them and compares every line with the published logs. It takes several minutes. `python3 dev/pair6.py` and `python3 dev/pair8.py` recompute the comparisons.

## Next
Noisy measurements, then one final test with a plan published first, on laws from other sciences that were never used in development.

## Sources
`eq_WassimTenachi.csv` is the AI Feynman equation list as distributed with [PhySO](https://github.com/WassimTenachi/PhySO) (MIT, see `LICENSE-PhySO.txt`). Its formulas agreed with two other public copies.
