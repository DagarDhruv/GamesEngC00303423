# Lab 09 — Report

**Name:** Dhruv Dagar
**StudentID:** C00303423

## Characteristics and blocks

| Characteristic | Blocks |
|----------------|--------|
| name  | empty, whitespace-only, single-char, normal |
| qty   | ≤ 0, 1..998, 999, **1000**, > 1000 |
| weight | ≤ 0, 1..99999, 100000, > 100000 |

## Fault-detection table

| Suite | Rows on correct SUT | Fails on faulty SUT? |
|-------|--------------------:|----------------------|
| EachChoice | 14 (all pass) | No – 0 of 14 rows fail |
| Pairwise   | 20 (all pass) | Yes – 2 of 20 rows fail (PW.S.q1000.w50k,PW.M.q1000.w100k) |

## Report (150–250 words)

Pairwise detected the fault, but Each Choice missed it. The fault was caused by changing qty >= 1000 to qty > 1000, meaning only the exact value of qty == 1000 produces a different result. My Each Choice tests used one value from each block (−1, 0, 500, 999 and 2000), so none tested 1000 and all passed, even with the fault present. Pairwise included 1000 in combinations with the weight blocks and expected QTY_TOO_LARGE, but the faulty build returned OK, causing the tests to fail.

Two other Pairwise rows with qty == 1000 had an empty name. Since EMPTY_NAME is checked first, those tests passed and did not reveal the fault. This highlights that the choice of blocks to combine is just as important as the number of test cases.

If I were working on a real project with limited time, I would choose Pairwise. It only required 6 extra test cases compared with Each Choice (20 instead of 14), but it found a fault that Each Choice missed. I would also include specific boundary tests for 999, 1000 and 1001, as testing around boundaries is an effective way to catch faults like this.
## Screenshots

* `screenshots/vscode.png`
* `screenshots/terminal.png`