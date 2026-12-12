# Problem 12: Frequency Recalibration System

Source: supplied screenshots of the 2025 CodeWars problem booklet.

## Problem description

In a future quantum communication network, data is transmitted as a string `s`.
Each uppercase English letter from `A` to `Z` represents a distinct energy
frequency. Cosmic microwaves and magnetic-field interference can disrupt the
signal during transmission.

Engineers can activate the Frequency Recalibration System to perform at most `k`
recalibrations. Each recalibration changes any one character of `s` to any other
uppercase English letter.

Find the maximum possible length of a contiguous substring whose characters are
all identical after at most `k` recalibrations. Output that length and all possible
corrected strings that achieve it.

## Constraints

- `1 <= s.length <= 10^5`
- `s` contains only uppercase English letters (`A` to `Z`).
- `0 <= k < s.length`

## Input format

- Line 1: the string `s`.
- Line 2: the integer `k`.

## Output format

- Line 1: the maximum length of a substring containing identical characters.
- Following lines: all corrected strings that achieve this maximum, one per line.

The booklet calls the longest uniform substring the **key string**. Order the
corrected strings as follows:

1. A string whose key string starts earlier (closer to the left) comes first.
2. If key strings start at the same position but use different letters, list them
   in alphabetical order (`A` to `Z`).

## Examples

### Example 1

Input:

```text
AABBAA
2
```

Output:

```text
6
AAAAAA
```

Changing the two `B` characters to `A` makes the entire string uniform.

### Example 2

Input:

```text
ABCCDC
1
```

Output:

```text
4
ABCCCC
```

Changing `D` to `C` creates a uniform substring of length 4.

### Example 3

Input:

```text
AAAABBBAAAA
2
```

Output:

```text
6
AAAAAABAAAA
AAAABAAAAAA
```

The longest stable segment has length 6. There are two optimal ways to modify the
string:

- Change the leftmost two `B` characters to `A`: `AAAAAABAAAA`.
- Change the rightmost two `B` characters to `A`: `AAAABAAAAAA`.

The first corrected string is listed first because its length-6 uniform substring
starts earlier.

## Repository files

- [C++ implementation](solution.cpp)
- Public examples: [1](public_test_case/1.in), [2](public_test_case/2.in),
  [3](public_test_case/3.in), with matching `.ans` files in
  [public_test_case/](public_test_case/)
- [Additional test cases](private_test_case/)
- [PowerShell test runner](test_all_cases.ps1)

The implementation finds the optimal length with a sliding window, then visits
windows from left to right and target letters from `A` to `Z`. It considers every
target that fits the recalibration budget, including letters that were not the
most frequent in the original window. When `k = 0`, it outputs the unchanged
string once.

Results are written as they are found. For `r` corrected strings, the total time
is `O(26n + rn)` and auxiliary space is `O(n)`; the output itself contains `rn`
characters.
