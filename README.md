# CodeWars 2025

Problem statements, solution implementations, and test cases for problems 11 and
12 of the 2025 CodeWars booklet. The statements below are based on the supplied
screenshots of the booklet.

| Problem | Title | Task |
| --- | --- | --- |
| 11 | [The Mole Family's Maze Path](Mole%20Family%20Maze/README.md) | Find the shortest path between two rooms in a binary tree using `L`, `R`, and `U`. |
| 12 | [Frequency Recalibration System](Frequency%20Recalibration%20System/README.md) | Use at most `k` character replacements to maximize a uniform substring and output all optimal corrected strings in the required order. |

Each problem directory contains only its statement (`README.md`), solution source
files, public examples in `public_test_case/`, additional cases in
`private_test_case/`, and `test_all_cases.ps1`. Each `.in` file is paired with an
expected-output `.ans` file with the same name. The test runner checks both test
directories and reports execution times without changing the expected answers.

From either problem directory, compile and test the C++ solution with:

```powershell
g++ -std=c++11 -O2 -Wall -Wextra solution.cpp -o solution.exe
.\test_all_cases.ps1 solution.exe
```

The runner exits with a nonzero status if an answer is missing, a program fails,
or its output is incorrect. Output comparison is case-sensitive; line endings
and final newline differences are ignored.

See each problem's README for its constraints, input and output formats, and
worked examples.
