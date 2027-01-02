*This project has been created as part of the 42 curriculum by gukumar, mhajaala*

# Push_swap

## Description

**Push_swap** is a 42 sorting project. You sort a list of integers using two stacks and a small set of moves.

The program prints the list of moves that sorts stack `a` in ascending order (smallest on top).

### Stacks and Operations

There are two stacks, `a` and `b`:
- At the start, `a` holds unique positive and negative integers. `b` is empty.
- At the end, `a` is sorted with the smallest value on top, and `b` is empty.

Available moves:
- `sa` (**swap a**): Swap the top two elements of `a`.
- `sb` (**swap b**): Swap the top two elements of `b`.
- `ss`: `sa` and `sb` together.
- `pa` (**push a**): Move the top of `b` to the top of `a`.
- `pb` (**push b**): Move the top of `a` to the top of `b`.
- `ra` (**rotate a**): Shift `a` up by one. The first becomes the last.
- `rb` (**rotate b**): Shift `b` up by one. The first becomes the last.
- `rr`: `ra` and `rb` together.
- `rra` (**reverse rotate a**): Shift `a` down by one. The last becomes the first.
- `rrb` (**reverse rotate b**): Shift `b` down by one. The last becomes the first.
- `rrr`: `rra` and `rrb` together.

---

## Team Contributions

Two learners built this project:
- **gukumar**:
  - Stack structure (doubly linked list), all stack moves and memory management.
  - Disorder metric, index normalization and the medium chunk sort (O(n√n)).
  - `--bench` mode, which reports to standard error.
- **mhajaala**:
  - Argument parsing, input formats, `INT_MIN` / `INT_MAX` checks, duplicate detection and error handling.
  - Simple selection sort (O(n²)), rotation detector and complex radix sort (O(n log n)).
  - Small-size sorting and the adaptive strategy integration.

---

## Instructions

### Compilation

The `Makefile` uses `cc` with `-Wall -Wextra -Werror` and does not relink unnecessarily.

```bash
# Compile push_swap
make

# Remove object files
make clean

# Remove object files and executables
make fclean

# Recompile the entire project
make re
```

### Execution

#### 1. Standard Execution
```bash
./push_swap 2 1 3 6 5 8
```
You can also pass the numbers as one quoted string:
```bash
./push_swap "2 1 3 6 5 8"
```

#### 2. Strategy Selector Flags
Use a flag to choose the sorting strategy:
- `--simple`: O(n²) algorithm.
- `--medium`: O(n√n) chunk algorithm.
- `--complex`: O(n log n) radix algorithm.
- `--adaptive`: Chooses based on disorder (default).

Examples:
```bash
./push_swap --simple 5 4 3 2 1
./push_swap --medium 4 67 3 87 23
./push_swap --complex 4 67 3 87 23
./push_swap --adaptive 4 67 3 87 23
```

#### 3. Benchmark Mode (`--bench`)
`--bench` prints statistics to `stderr`. The moves still go to `stdout`.
```bash
./push_swap --bench 2 1 3 6 5 8
```
Example output on `stderr`:
```
[bench] Disorder: 13.33%
[bench] Strategy: Simple (O(n^2))
[bench] Total operations: 12
[bench] Operations breakdown:
[bench]   sa: 1
[bench]   sb: 0
[bench]   ss: 0
[bench]   pa: 4
[bench]   pb: 4
[bench]   ra: 2
[bench]   rb: 0
[bench]   rr: 0
[bench]   rra: 1
[bench]   rrb: 0
[bench]   rrr: 0
```

---

## Disorder Metric and Algorithm Architectures

### 1. Disorder Metric (VI.3.2)
Disorder shows how far stack `a` is from sorted. It is the share of number pairs that are in the wrong order, measured before any move.

- **0%**: Already sorted.
- **100%**: Fully reversed.
- Values in between show partial disorder.

### 2. Implemented Strategies

#### A. Simple Strategy: Small Sort and Selection Sort — $O(n^2)$
- **How it works**: Inputs of up to 3 values use a dedicated three-value sort. Inputs of 4 or 5 values move the smallest values to `b`, sort the remaining three, and return the values to `a`. Larger inputs use selection sort, rotating the smallest value to the top and pushing it to `b`.
- **Complexity**: O(n²) moves, O(1) extra space.

#### B. Medium Strategy: Chunk-Based Partitioning — $O(n\sqrt{n})$
- **How it works**: Replaces each number with its rank.
  - First, pushes values from `a` to `b` in groups (chunks), so `b` is roughly sorted.
  - Then, brings the largest remaining value back to `a` each time, using the shortest rotation.
- **Complexity**: O(n√n) moves, O(1) extra space.

#### C. Complex Strategy: Bitwise LSD Radix Sort — $O(n \log n)$
- **How it works**: Ranks the numbers, then sorts them one binary bit at a time, starting from the lowest bit.
  - If the bit is `1`, the value stays in `a` (`ra`).
  - If the bit is `0`, it goes to `b` (`pb`).
  - After each pass, everything returns to `a` (`pa`).
- **Complexity**: O(n log n) moves, O(1) extra space.

#### D. Custom Adaptive Strategy
This strategy checks the disorder first, then picks an algorithm:
1. **Low Disorder (below 20%) $\to O(n^2)$**:
   - *Why*: Little needs fixing. If the stack is only rotated, rotating it back is enough. Otherwise, selection sort is used.
2. **Medium Disorder (20% to below 50%) $\to O(n\sqrt{n})$**:
   - *Why*: Chunk sorting handles moderate disorder with fewer moves.
3. **High Disorder (50% or more) $\to O(n \log n)$**:
   - *Why*: Radix sort keeps the move count predictable, even for reversed input.

---

## Performance Benchmark Results

The performance targets below apply to adaptive mode; explicitly selected strategies may have different operation counts.

| Input Size | Mean operations | Observed range | 42 good target |
|---|---:|---:|---:|
| **100 numbers** | 816 | 532–1,084 | < 1500 |
| **500 numbers** | 5,838 | 4,930–6,784 | < 8,000 |

These are sample results. Actual counts depend on the input order.

---

## Resources and AI Usage

### References
- Knuth, Donald E. *The Art of Computer Programming, Volume 3: Sorting and Searching*. Addison-Wesley.
- Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. *Introduction to Algorithms* (3rd ed.). MIT Press.
- Push_swap algorithmic guides and visualizers (k-sort butterfly partitioning, dual-stack sorting models).

### AI Usage Description
As required by Chapter III of the Push_swap subject, AI was used for:
- **Architectural Discussion & Prompting**: Comparing algorithm trade-offs, based on the number of Push_swap moves rather than comparisons.
- **Edge Case Analysis**: Designing tests for `INT_MIN`, `INT_MAX`, single elements, duplicates, sorted and reversed input, empty strings and non-numbers.
- **Code Review & Norm Checking**: Checking the code against 42 Norminette rules (function length, variable declarations, forbidden control structures).