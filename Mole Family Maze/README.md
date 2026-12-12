# Problem 11: The Mole Family's Maze Path

Source: the supplied screenshots of the 2025 CodeWars problem booklet. This Markdown version preserves the problem's rules, constraints, and examples.

## Problem description

Mother Mole lives in an underground home arranged as a binary tree. Each node represents a room numbered from `1` to `n`, and each room can have a left child room and a right child room.

She wants to travel from room `start` to room `destination`. Find the shortest path between the two rooms and output the exact sequence of moves she should take.

| Direction | Move |
| --- | --- |
| `L` | Move to the left child room. |
| `R` | Move to the right child room. |
| `U` | Move to the parent room. |

## Technical specifications

- There are `n` rooms, each with a unique number from `1` to `n`.
- `2 <= n <= 10^5`.
- `1 <= start, destination <= n`.
- `start != destination`.

## Input format

- Line 1: Two space-separated integers, `start` and `destination`.
- Line 2: Space-separated integers and the literal string `null`, representing the binary tree in level order. The room numbers are from `1` to `n`; `null` indicates a missing node.

## Output format

Output a single string containing the shortest path directions, using only `L`, `R`, and `U`.

## Example 1

Input:

```text
2 5
3 4 6 null 2 5 1
```

Output:

```text
UURL
```

The tree is:

```text
        3
      /   \
     4     6
      \   / \
       2 5   1
```

Mother Mole follows the path `2 -> 4 -> 3 -> 6 -> 5`: move up to `4`, up to `3`, right to `6`, then left to `5`. The resulting direction string is `UURL`.

Repository fixtures: [input](public_test_case/1.in) and [expected output](public_test_case/1.ans).

## Example 2

Input:

```text
2 1
2 1
```

Output:

```text
L
```

The tree is:

```text
  2
 /
1
```

Mother Mole starts in room `2` and moves to its left child, room `1`. The direction string is `L`.

Repository fixtures: [input](public_test_case/2.in) and [expected output](public_test_case/2.ans).

## Repository files

- [solution.cpp](solution.cpp): parent pointers and the lowest common ancestor.
- [solution2.cpp](solution2.cpp): iterative root-to-node paths and their common prefix.
- [solution.c](solution.c) and [solution.py](solution.py): parent-pointer implementations in C and Python.
- All implementations avoid recursion and support the maximum tree size. They use
  `O(n)` time and `O(n)` auxiliary space.
- [Public test cases](public_test_case/) and [private test cases](private_test_case/).
- [PowerShell test runner](test_all_cases.ps1): checks both test directories and reports execution times.

Compile and test either C++ implementation:

```powershell
g++ -std=c++11 -O2 -Wall -Wextra solution.cpp -o solution.exe
.\test_all_cases.ps1 solution.exe
g++ -std=c++11 -O2 -Wall -Wextra solution2.cpp -o solution2.exe
.\test_all_cases.ps1 solution2.exe
```

The same runner also accepts the Python solution:

```powershell
.\test_all_cases.ps1 solution.py
```

To test the C implementation, compile `solution.c` with a C99 compiler and pass
the resulting executable to the runner.
