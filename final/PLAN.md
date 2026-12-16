# SCI-1 final test: plan, published before the run

AGI: NOT ESTABLISHED · RSI: EXPERIMENTAL · LEVEL E: NOT ESTABLISHED

Written and frozen on 16 December 2026, before any version of the engine was run on these test laws. The result will be published whatever it says.

## Questions
Do experiments the engine builds for itself help it find laws it has never practised on? Does building on its own earlier inventions help? Does learning which experiments to try first help?

## Test laws
58 equations from [ODEBench](https://github.com/sdascoli/odeformer) (MIT, commit `c919301`), collected by other researchers from biology, chemistry, physics and other fields. `prep_laws.py` chose them by a fixed rule and recorded every decision in `laws_decisions.tsv`. It kept equations with 2 to 4 inputs (variables and constants together) that the engine's symbols can express. It left out any with the same form as a practice law or an earlier test law. Of 117 equations, 58 were kept. Every input ranges from 1 to 5.

Claude, the AI agent running this study, saw only the counts before freezing the plan, not the selected formulas. But ODEBench is public and collects well-known models, so Claude knows many such equations in general.

## Procedure
- Engine: `sci1.cpp`, the corrected engine plus one line that prints the practice measurements. Practice: all 79 textbook laws in `../dev/sim.txt`.
- Seeds 101 to 110, not used before. 300 ideas per generation, three generations.
- Main run: 1% measurement error. Secondary runs: 0.1% and none.
- Limits per test law: 3,000 measurements and 200,000 formula tries. The "all invention work" rival gets the recursive version's invention tries as extra tries on the test laws.
- A law counts as solved if the whole rebuilt formula stays within 3 times the measurement error of the true, error-free law at 100 new points. Near zero, the error is taken relative to the law's median size. A close approximation can therefore pass.

## Planned tests, on the main run
| Test | Comparison |
|---|---|
| T1 | Own tools, three generations, recursive, against given tools with all the invention work as extra search. Both within 3,000 measurements |
| T2 | Recursive against never reusing its own tools, within 3,000 |
| T3 | Learned order against random order of the 42 given experiments, within 400 |
| T4 | Learned order within 400, against random order within 400 plus its share of the practice measurements |

T3 ignores the cost of practice; T4 charges for it. Practice counted in T4 is the round that sets the order.

**Supported** means all three: a gain of at least 3 points, a 95% interval above zero, and a Holm-corrected p below 0.05. Scores are averaged over seeds for each law. Intervals resample laws; p-values flip the sign of each law's difference. Anything else is **not supported**. With 58 laws, small gains cannot be ruled out.

Recursive improvement will be claimed only if T1 and T2 are both supported, and then only as a narrow result.

## Predictions
T1 and T2 not supported. T3 supported. T4 not supported.

## If something goes wrong
A crash will be fixed and reported, and the run restarted from the beginning. There will be no other changes after the first test score. Anything unplanned will be labelled as such.

## Commands
```
g++ -O2 -std=c++17 -o final/sci1 final/sci1.cpp
final/sci1 final 10 300 0.01 101 > final/raw_0.01.txt     # then 0.001 and 0
cd final && python3 analyze.py raw_0.01.txt raw_0.001.txt raw_0.txt
```

## Who did what
Claude wrote the engine, the kit of steps, the learning rule, the controls, the selection rule and this plan. The engine chooses the order of experiments, builds new ones, keeps or drops them, and proposes the formulas. Rehearsals used old practice laws only.
