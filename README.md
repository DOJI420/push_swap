*This project has been created as part of the 42 curriculum by yibn-yah, nmoujahi.*

<h1 align="center" style="font-size: 45px;">push_swap</h1>
<p align="center"><i>Because Swap_push doesn't feel as natural</i></p>

## Description

**push_swap** sorts a stack of integers using only two stacks (`a` and `b`) and a limited set of operations, while aiming to produce a **small number of operations**.

The program reads a list of integers, computes how disordered the stack is, picks a sorting strategy, and prints the operations (one per line) on `stdout`.

The project implements four strategies, each with a different complexity class measured in **number of push_swap operations generated**:

| Strategy | Flag | Complexity |
|---|---|---|
| Simple | `--simple` | O(n²) |
| Medium | `--medium` | O(n√n) |
| Complex | `--complex` | O(n log n) |
| Adaptive (default) | `--adaptive` | depends on disorder of the stack |

A bonus `checker` program replays a list of operations on a stack and tells whether it ends up sorted.

---

## Instructions

### Compilation

```bash
make          # builds push_swap
make bonus    # builds checker
make clean    # removes object files
make fclean   # removes objects and binaries
make re       # fclean + all
```

### Usage

```bash
./push_swap <integers...>
./push_swap --simple <integers...>
./push_swap --medium <integers...>
./push_swap --complex <integers...>
./push_swap --adaptive <integers...>
./push_swap --bench <integers...>
./push_swap --bench --complex <integers...>
./push_swap --complex --bench <integers...>
```

### Testing

```bash
shuf -i 1-1000 -n 500 > args.txt && ./push_swap $(cat args.txt) > ops.txt && wc -l < ops.txt && ./checker_linux $(cat args.txt) < ops.txt

shuf -i 1-500 -n 100 > args.txt && ./push_swap $(cat args.txt) > ops.txt && wc -l < ops.txt && ./checker_linux $(cat args.txt) < ops.txt

shuf -i 1-200 -n 50 > args.txt && ./push_swap $(cat args.txt) > ops.txt && wc -l < ops.txt && ./checker_linux $(cat args.txt) < ops.txt
```

### Examples

```bash
./push_swap 2 1 3 6 5 8
./push_swap --complex 4 67 3 87 23
./push_swap "4 67 3 87 23"

ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker $ARG
```

- With no arguments, nothing is printed.
- On invalid input (non-integer, out of `int` range, duplicates), `Error` is printed on `stderr`.
- `--bench` prints statistics on `stderr` only, so the operations on `stdout` stay clean:

```bash
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
./push_swap --bench $ARG 2> bench.txt | ./checker $ARG
cat bench.txt
```

Example benchmark output:

```text
[bench] disorder:  49.93%
[bench] strategy:  Adaptive / O(n√n)
[bench] total_ops:  7997
[bench] sa: 0  sb: 0  ss: 0  pa: 500  pb: 500
[bench] ra: 4840  rb: 1098  rr: 0  rra: 0  rrb: 1059  rrr: 0
```

### Checker (bonus)

```bash
./checker 3 2 1
sa
rra
^D  # (Ctrl + D)
```

The checker reads operations from `stdin` (one per line), executes them, and prints `OK` if `a` is sorted and `b` is empty, `KO` otherwise. Invalid arguments or instructions print `Error` on `stderr`.

---

# Algorithms

### Allowed stack operations

| Operation | Meaning |
|---|---|
| `sa` / `sb` | Swap the top two values of Stack A / Stack B |
| `ss` | Perform `sa` and `sb` together |
| `pa` / `pb` | Push the top value from B to A / A to B |
| `ra` / `rb` | Rotate A / B upwards: the top value becomes the bottom value |
| `rr` | Perform `ra` and `rb` together |
| `rra` / `rrb` | Reverse-rotate A / B: the bottom value becomes the top value |
| `rrr` | Perform `rra` and `rrb` together |

### Disorder metric

Disorder measures how far the initial stack `a` is from being sorted, as a number between `0` and `1`.

1. **Look at every pair of numbers in the stack.**
2. **A pair is a mistake when the bigger number comes before the smaller one.**
3. **Divide the number of mistakes by the total number of pairs.**

```text
disorder = mistakes / total pairs
```

| Stack | Mistakes | Total pairs | Disorder |
|---|---|---|---|
| `1 2 3` | 0 | 3 | `0` (sorted) |
| `2 1 3` | 1 | 3 | `0.33` |
| `3 2 1` | 3 | 3 | `1` (worst case) |

For a stack of `n` numbers, the total number of pairs is `n * (n - 1) / 2`.

It is computed once, before any move, with two nested loops: O(n²) time, O(1) space. It doesn't generate any operation, so it doesn't affect the operation count.

### Ranking (shared preprocessing)

The medium and complex algorithms first replace each value with its **rank** (its position in the sorted order, from `0` to `n-1`), stored in the node.

Ranks are assigned by comparing each element with every other element and counting how many values are smaller than it.

Working with ranks makes values contiguous, which is useful for chunking and radix sorting. It also handles negative numbers naturally.

## Simple — O(n²): Selection Sort

1. **Extract minimums:** While `a` has more than 3 elements and is not already sorted, find the minimum, rotate it to the top using the shortest direction (`ra` or `rra`), and push it to `b` (`pb`).
2. **Sort the remaining elements:** Sort the remaining 3 (or fewer) elements directly.
3. **Restore the stack:** Push everything back from `b` to `a` (`pa`). Since the minimums were pushed in increasing order, they return to `a` in ascending order.

**Complexity:** Each extraction requires at most \(n/2\) rotations and one push. Repeating this for up to \(n\) elements gives a maximum of approximately \(n^2/2\) rotations, plus the pushes and remaining operations. Therefore, the operation count is **O(n²)**.

**Justification:** The algorithm repeatedly searches for the smallest element in the unsorted portion of the stack. Each search examines up to \(n\) elements, and this process is repeated up to \(n\) times. The number of operations therefore grows quadratically as the input size increases. This makes it suitable for small inputs, where its straightforward approach is effective.

**Extra space:** O(1) auxiliary space in the stack model. Existing nodes are moved between stacks rather than creating additional ones.

---

## Medium — O(n√n): Chunk Sorting

1. **Assign ranks:** Compute ranks and divide them into approximately \(\sqrt n\) chunks, each containing approximately \(\sqrt n\) ranks.
2. **Push chunks:** Process one chunk at a time. Scan `a` and push elements belonging to the current rank range to `b` (`pb`). Rotate elements outside the range (`ra`).
3. **Restore in order:** Repeatedly find the largest rank in `b`, rotate it to the top using the shortest direction (`rb` or `rrb`), and push it back to `a` (`pa`).

**Complexity:** There are approximately \(\sqrt n\) chunks. Each chunk requires scanning up to \(n\) elements, giving:

**O(n × √n) = O(n√n)**

During restoration, finding each maximum requires at most approximately \(\sqrt n/2\) rotations within the current chunk. Across \(n\) elements, this also gives O(n√n) operations.

**Justification:** Dividing the input into smaller groups reduces the amount of searching needed when restoring elements. Instead of searching through the entire stack for every maximum, the algorithm works with groups of approximately \(\sqrt n\) elements. The scanning and restoration phases are both bounded by O(n√n), so the overall operation complexity remains **O(n√n)**.

**Extra space:** O(n) for the rank information. The existing stack nodes are reused.

---

## Complex — O(n log n): LSD Radix Sort

1. **Assign ranks:** Convert the values into ranks forming a permutation of `0` to `n-1`.
2. **Small inputs (n ≤ 5):** Push the smallest ranks to `b` (rotate `a` with `ra` until the next wanted rank is on top, then `pb`) until 3 elements remain, sort those with `sort_three`, then push everything back with `pa`. At most 13 moves for 5 elements.
3. **Process bits:** Starting from the least significant bit, process each bit position:
   - Push elements whose current bit is `0` to `b` (`pb`).
   - Rotate elements whose current bit is `1` in `a` (`ra`).
   - Empty `b` by inspecting the next bit: push elements whose next bit is 1 back to `a` (`pa`), and rotate elements whose next bit is 0 in `b` (`rb`) so they stay in `b` for the next pass (on the final bit, push all remaining elements to `a`).

**Complexity:** Since ranks range from `0` to `n-1`, the number of bits needed is approximately \(\lceil\log_2 n\rceil\). Each pass processes all \(n\) elements and uses at most \(2n\) operations: one push or rotation per element, followed by pushing the elements back. The n ≤ 5 case is bounded by a constant, so it does not change the complexity.

Therefore:

**O(n × log n) = O(n log n)**

**Justification:** Each pass sorts the stack according to one bit, while preserving the ordering established by the previous passes. Processing bits from least significant to most significant eventually sorts the complete rank values. The number of passes depends only on the number of bits, not on the initial order, so this gives O(n log n) operations for any input.

**Extra space:** O(n) for the rank information. The auxiliary stack `b` reuses the existing nodes.

## Adaptive (default)

The strategy is chosen from the measured disorder:

| Disorder | Strategy | Class |
|---|---|---|
| `< 0.2` | Simple (selection) | O(n²) |
| `0.2 ≤ d < 0.5` | Medium (chunks) | O(n√n) |
| `≥ 0.5` | Complex (radix) | O(n log n) |

**Rationale and complexity:** The thresholds determine which strategy is selected based on the input's disorder. A nearly sorted stack has few inversions, so Simple Sort is sufficient. It also stops early as soon as `a` is sorted and requires no rank preprocessing. As disorder increases, a strategy with a better operation bound becomes more suitable. Highly disordered stacks (`≥ 0.5`) use Radix Sort, whose operation count depends on the input size rather than its initial order.

The operation complexity depends on the selected strategy: O(n²) for Simple, O(n√n) for Medium, and O(n log n) for Complex. Therefore, the overall worst-case complexity of Adaptive Sort is **O(n²)**, since it can select Simple Sort.

**Space complexity:** O(1) for the simple regime and O(n) for the medium and complex regimes, which require rank information. Disorder computation also requires O(1) auxiliary space.

## Operation-count growth (illustrative)
```
Operations
    ^
1000┤                      ⣸  O(n²)                                        ⣠⠞  O(n√n)
    │                     ⢀⡇                                            ⢀⡤⠞⠁
    │                     ⣸                                           ⢀⡴⠋
    │                    ⢀⡇                                         ⢀⡴⠋
    │                    ⣸                                        ⢀⡴⠋
    │                   ⢀⡇                                      ⣀⡴⠋
 750┤                   ⡼                                     ⣠⠞⠁
    │                  ⢠⠇                                  ⢀⡤⠞⠁
    │                  ⡞                                 ⢀⡴⠋             ⣀⡤⠖⠋  O(n log n)
    │                 ⢰⠃                               ⣠⠖⠋           ⢀⣠⠴⠋⠁
    │                ⢀⡏                             ⢀⡤⠞⠁         ⢀⣠⠴⠚⠉
    │                ⡼                            ⣠⠴⠋        ⢀⣠⠴⠚⠉
 500┤               ⢰⠃                         ⢀⡤⠞⠁       ⣠⠴⠚⠉
    │              ⢀⡏                        ⣠⠖⠋      ⣀⡤⠖⠋⠁
    │              ⡞                      ⣀⡴⠋⠁    ⣀⡤⠖⠋⠁
    │             ⣸⠁                   ⢀⡴⠚⠁  ⢀⣠⠤⠖⠋⠁
    │            ⣰⠃                 ⢀⡤⠞⠉ ⢀⣠⠴⠚⠉
 250┤           ⢰⠃               ⣀⡤⠞⠉⣀⣠⠴⠚⠉
    │          ⢠⠏             ⣀⡴⠚⣁⡤⠖⠋⠁
    │         ⣰⠋          ⢀⣠⢖⣫⠵⠚⠉⠁
    │        ⣰⠃       ⢀⣠⣴⠾⠟⠋⠉
    │      ⢀⡞⠁    ⣀⣠⠴⠞⠛⠉
    │    ⢀⡴⠋⢀⣀⣤⠴⠒⠋⠉
   0┤⣀⣠⣤⠾⠽⠒⠛⠉⠁
    └────────────────────────────────────────────────────────────────────────>  Elements (n)
     0             20            40             60            80            100
```

### The graph illustrates the relative growth rates; it is not a plot of measured operation counts.

## Project structure

All files are kept directly in the repository root:

```text
push_swap/
├── Makefile
├── README.md
├── push_swap.h
├── checker_bonus.h
├── get_next_line_bonus.h
├── libft.h
├── main.c
├── main_bonus.c
├── check_errors.c
├── parse_args.c
├── flag_parse.c
├── push.c
├── swap.c
├── rotate.c
├── rev_rotate.c
├── push_bonus.c
├── swap_bonus.c
├── rotate_bonus.c
├── rev_rotate_bonus.c
├── checking_bonus.c
├── simple_sort.c
├── medium_sort.c
├── complex_sort.c
├── adaptive_sort.c
├── sort_utils.c
├── stack_utils.c
├── bench.c
├── get_next_line_bonus.c
├── get_next_line_utils_bonus.c
├── ft_bzero.c
├── ft_isdigit.c
├── ft_lstadd_back.c
├── ft_lstadd_front.c
├── ft_lstdelone.c
├── ft_lstlast.c
├── ft_lstclear.c
├── ft_lstnew.c
├── ft_lstsize.c
├── ft_putchar_fd.c
├── ft_putnbr_fd.c
├── ft_putstr_fd.c
├── ft_split.c
├── ft_strlen.c
└── ft_strncmp.c
```

## Bonus: checker

`checker` is a small program that verifies the output of `push_swap`. It takes the same stack `a` as arguments, reads operations from `stdin` (one per line), executes them silently, and reports whether the stack ends up sorted.

### Build

```bash
make bonus
```

### Usage

```bash
./checker <integers...>
```

```bash
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker $ARG
```

```bash
printf "sa\nrra\n" | ./checker 3 2 1
```

### Output

| Result | Output | Stream |
|---|---|---|
| `a` sorted and `b` empty | `OK` | stdout |
| Any other final state | `KO` | stdout |
| Invalid argument or instruction | `Error` | stderr |

### How it works

1. **Parse the arguments** into stack `a`, validating integer values, duplicates, and integer range. With no arguments, the program exits silently.
2. **Read all instructions** from `stdin` line by line using `get_next_line`.
3. **Store the instructions** in a linked list, preserving their original order.
4. **Validate and execute the instructions** by traversing the stored list. Each instruction must match one of `sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, or `rrr`. Invalid instructions print `Error` and trigger memory cleanup.
5. **Check the final state:** print `OK` if `b` is empty and `a` is sorted in ascending order; otherwise, print `KO`.
6. **Free allocated memory**, including both stacks and the instruction list.

The checker uses its own silent versions of the stack operations (`*_bonus.c`), so executing a move never prints anything.

### Error examples

```bash
./checker 1 1   # Error
./checker 1 two 3   # Error
printf "xx\n" | ./checker 2 1   # Error
```

## Resources

- 42 subject: *push_swap*
- [Big-O notation](https://en.wikipedia.org/wiki/Big_O_notation)
- [Chunk sort](https://medium.com/@jamierobertdawson/push-swap-the-least-amount-of-moves-with-two-stacks-d1e76a71789a)
- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort)
- [Selection sort](https://en.wikipedia.org/wiki/Selection_sort)
- [Inversion (discrete mathematics)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics))

## Contributions

**YAHYA:** Implemented the benchmarking system, including operation counting, performance metrics, and benchmark output to evaluate sorting strategies. Developed and refined command-line option handling, allowing benchmark mode (`--bench`) to work independently of sorting strategy flags and in different argument orders. Worked on integrating the different sorting strategies, analyzing their operation complexity, and testing their correctness and performance. Also contributed to project documentation, explaining the algorithms, their complexity, and the design decisions behind the implementation, and implemented the bonus part with help from his teammate.

**NOUR EL HOUDA:** Designed and developed an optimized sorting program in C using two stacks implemented as linked lists (`t_list`). Initialized the repository, laid the groundwork for the project, and contributed to the Makefile (alongside my teammate, who finalized the file placement and build configuration). Implemented secure argument and flag parsing, built comprehensive error handling across the entire program, and developed all core stack manipulation instructions (swap, push, rotate, reverse rotate). Also designed a selection sort algorithm with shortest-path rotations for simple inputs, and debugged and optimized the operation complexity of the chunk-based medium sort algorithm to ensure accurate, minimal-operation sorting on larger data sets.

**Overall:** Both students worked together to complete the project and support each other's contributions.

### Use of AI

AI was used as a support tool. Specifically, it was used for:

- **Debugging:** explaining compiler and linker errors (for example, conflicting prototypes, undefined references, and Makefile target issues).
- **Code review:** pointing out bugs and Norm violations in code we had already written (inverted `ft_strncmp` conditions, function length, leaks on error paths).
- **Makefile:** reviewing rules, include paths and the `bonus` target.
- **Testing:** suggesting test cases for `push_swap` and `checker`, including comparisons with the provided `checker_linux`.
- **Documentation:** helping structure this README.

The sorting algorithms, the disorder computation, the checker logic and the benchmark output were designed and written by us.
