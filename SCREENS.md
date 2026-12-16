# SCI-1 screens (development only, nothing frozen, nothing published)
Tasks: 100 published physics equations (AI Feynman list, three public copies agree). Not written by CAIN's developers. Claude wrote the search code.

## Screen 1, 16 December 2026: does choosing experiments wisely help?
79 equations with at most 4 variables, 60,000 candidate laws each by plain enumeration, noise 10% of the spread, 10 repeats. dev/s1.cpp, dev/s1_010.log.
- The true law was among the candidates for only 8 of 79 equations.
- On those 8, solved after 3 measurements: random 65%, spread out 71%, disagreement 79%, perfect choice 100%. After 6, every method solved all of them.
- Reading: choosing experiments helps a little with very few measurements. The bottleneck is producing the right law at all (71 of 79 missed), so the next screen is about hypothesis generation.
- Limits: 8 easy laws, one noise level, no error bars.

Next screen: how many of the 79 laws come into reach with (a) more plain search, (b) a symbol preference learned from other laws, with the tested law and its near-copies left out, (c) units, and (d) equal total work for every arm. Units are outside knowledge: report them separately from what is learned.

## Screen 2: do lessons from other laws help find a new one? (dev/s2.cpp, s2_2M_part1/2.log)
77 laws finished of 79 (part 1 was cut off by a time limit; check part 2 for the rest). Lessons are symbol-pair counts from the published formulas of other laws, leaving out the same chapter and identical shapes. At 2 million tries: lessons 51, plain search without repeats 31; 20 laws only with lessons, 0 only without. Both fit one free multiplier ("scale"). These are TRUE lessons, so an upper reference, not self-teaching.

## Screen 3: can the system teach itself? (dev/s3.cpp, dev/s3.log)
Practice laws give measurements only, never formulas. Practise on volume I, test on II+III, then the reverse: 79 test laws in all. Table learned only from laws found in practice. 200,000 tries per test law; "direct" also gets all the practice tries.
- Solved of 79: plain 23, direct 31, taught by plain search 42, frozen after one round 42, feedback 42, true lessons 44.
- Feedback found more laws in practice (20 and 23) than frozen (18 and 16) or plain search (15 and 15), but solved no more test laws at full budget.
- First case in today's studies where self-taught lessons beat direct search, which had 535,000 to 678,000 tries per law.

Weak points to attack before any plan: plain search keeps at most 400,000 stored parts, which may hold direct back; no noise; both directions come from one textbook; only 79 laws; tries are counted, not time; a stronger outside rival is needed.
Who did what: Claude wrote the grammar, the search, the free-multiplier trick and the learning rule. The system found the practice laws and learned the table from them. The laws themselves are long known; nothing here is a new discovery.

## Backlog
1. Remove the storage limit on direct search, and compare on time as well as tries.
2. Add measurement noise.
3. Test on equations from other sources and sciences (for example biology and engineering), never used in development.
4. Let it invent reusable pieces (such as 1/sqrt(1 - v^2/c^2)) and see whether they add anything to the table.
5. Compare with an established outside tool.

## Screen 4: tougher rivals (dev/s4.cpp, dev/s4.log, dev/pair.py)
Same test as screen 3, with no storage limit on direct search. Solved of 79 at 200,000 tries: feedback 42, taught by plain search 42, frozen 42, true lessons 44, hand-set preferences 40, symbol counts only 39, direct 31.
- The lead over direct search was not caused by the storage limit (+12, -1, sign test p 0.003, uncorrected).
- **But self-teaching did not clearly beat a short list of preferences written by hand (+4, -2) or plain symbol counts (+4, -1).** Most of what it learned is that physics uses * and /. It did lead at small budgets (2,000 tries: 24 v 14 for the hand-set list).
- True lessons reach only 44, so better preferences of this kind cannot get much further.

## Screen 5: controlled experiments (dev/s5.cpp, dev/s5.log)
The system may choose inputs. It changes one or two at a time, tests whether the law splits into a product or a sum, and solves the pieces separately. All tries on all pieces are charged.
Solved of 79 within 2,000 / 20,000 / 200,000 tries: hand-set without splitting 14 / 23 / 40, with splitting 44 / 50 / 54. Self-taught without 24 / 32 / 42, with 43 / 48 / 53. No lessons, with splitting 41 / 43 / 51.
- Splitting added far more than learning did. Fitting an offset alone added nothing.
- Measurements per law rose from 192 to 502 on average; most are checks.
- **Splitting is a known method (AI Feynman). Claude wrote it; the system did not discover it.**
- Limits: no noise, exact control of every input, and each piece was checked but not the recombined law. One textbook.

## Next
1. Check the recombined law on fresh points.
2. Let the system find its own experiments: test guesses such as "only u/v matters" or "only u-v matters", built from its own operations, and learn from practice which to try first. Rivals: fixed order, random order, hand-set order, all at equal measurements and tries.
3. Noise. 4. Laws from other sciences as the sealed test.

## Screen 6: the system chooses its own experiments (dev/s6.cpp, dev/s6.log, dev/pair6.py)
42 possible experiments, generated from basic operations: 6 that split the law into a sum or product, 36 of the form "only p(u) op q(v) matters". The system practises on one part of the textbook with measurements only, records which guesses hold and what they cost, and orders them. Budget 800 measurements per practice law per round, 50,000 search tries per law. 79 laws x 3 seeds. A law counts only if the whole rebuilt formula matches on 100 fresh points.
% solved within 100 / 200 / 400 / 3,000 measurements:
- no experiments 38.0 / 38.0 / 38.0 / 38.0
- split only 43.0 / 62.0 / 62.0 / 62.0
- all 42, list order 20.3 / 60.8 / 65.8 / 65.8; random order 32.1 / 49.8 / 66.7 / 69.2; hand order 43.0 / 65.8 / 65.8 / 65.8
- learned order, one round 46.4 / 67.9 / 68.4 / 68.8; six rounds 47.3 / 67.9 / 68.8 / 68.8
- random order given the practice measurements as well 67.9 / 68.8 / 69.2 / 69.2
Reading: learning which experiments to try saves measurements. It does not solve more laws when measurements are plentiful. **One round did as well as six: no compounding.** Over only 36 or 43 test laws, practice did not repay its cost.
Who did what: Claude wrote the experiment generator, splitting, the ordering formula and the search preferences. The system learned the order. Testing for invariance is also known from AI Feynman.
Limits: no noise, full control of inputs, random order is one shuffle per seed, one textbook, development only, not published.
- Correction: labels in dev/s6.cpp and dev/s6.log say 41; the count is 42.
- Within 200 measurements, learned order minus: random +18.1 points [+11.8, +24.9]; list +7.2 [+2.5, +12.7]; hand +2.1 [-0.4, +5.1], not clear; split only +5.9 [+1.7, +11.0]. Uncorrected, development.
- Laws never solved include relativistic momentum and energy (I.15.1, I.48.2), where a speed appears twice. An experiment such as "law divided by v depends only on v/c" would be needed.

## Screen 7, first try (dev/s7_try.log): no gain
1 seed, 150 ideas per generation, 20,000 tries per law. Own tools solved no extra test laws; neither did the 8 tools written by Claude. A trace (dev/dbg7.cpp) showed the right tool applied but the search stopped too early: one piece needed 141,360 tries. Claude then raised the limit to 200,000 tries (and 160,000 when testing an idea), with 3 seeds and 300 ideas. **This change was made after seeing test results and by tracing five named laws. Two of them (I.15.1 and II.13.34) are among the four later gained.**

## Screens 7 and 8: the system builds its own tools (dev/s7.cpp, dev/s8.cpp, logs, dev/pair8.py)
Screen 8 is screen 7 plus one rival that gets all the invention work as extra search. All shared arms gave identical scores in both runs.
% of test laws solved within 200 / 400 / 800 / 3,000 measurements, 79 laws x 3 seeds:
- 42 given tools 68.4 / 71.3 / 71.3 / 71.3
- plus the same number of random new tools 68.4 / 71.3 / 71.3 / 71.3
- plus own tools, one generation 70.5 / 73.4 / 73.8 / 73.8
- plus own tools, three generations, never building on its own 70.9 / 74.3 / 74.7 / 74.7
- plus own tools, three generations, building on its own (recursive) 65.4 / 74.3 / 75.5 / 75.5
- plus 8 tools written by Claude 69.6 / 75.1 / 76.4 / 76.4
- given tools plus all invention work as extra search 69.2 / 72.2 / 72.2 / 72.2
Paired: dev/pair8.txt. Four laws gained, none lost, against the given tools (sign test p 0.125). Building on its own tools against not: +0.8 [0.0, +2.1], not shown.
