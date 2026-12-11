# Push_swap

## Description

Push_swap is a sorting project built around two stacks and a
deliberately restricted set of operations. The input is a collection of
unique integers placed in stack `a`; stack `b` starts empty. The first
supplied integer is the top of stack `a`.

The objective is to create a C program named `push_swap` that analyses
the input and prints a sequence of valid Push_swap operations. When
those operations are applied, stack `a` must contain the integers in
ascending order, with the smallest value at the top, and stack `b` must
be empty.

The challenge is not simply to sort the numbers. It is to find effective
ways to sort them while using as few Push_swap operations as possible.
The project therefore explores algorithm design, algorithmic complexity,
data structures, input validation, and performance measurement.

This subject requires **four distinct strategies**: a simple strategy, a
medium strategy, a complex strategy, and a custom adaptive strategy. The
program must allow a strategy to be selected at runtime. The adaptive
strategy is the default when no strategy selector is supplied.

## The project at a glance

  -----------------------------------------------------------------------
  Item                                Requirement
  ----------------------------------- -----------------------------------
  Main executable                     `push_swap`

  Language                            C

  Input                               A list of unique integers; the
                                      first argument is the top of stack
                                      `a`

  Initial state                       Stack `a` contains the input; stack
                                      `b` is empty

  Final state                         Stack `a` is ascending; stack `b`
                                      is empty

  Main output                         Push_swap operations, one per line,
                                      on standard output

  Error output                        `Error` followed by a newline on
                                      standard error

  Strategies                          Simple, medium, complex, adaptive

  Strategy selection                  `--simple`, `--medium`,
                                      `--complex`, `--adaptive`

  Default strategy                    Adaptive

  Benchmark option                    `--bench`

  Bonus executable                    `checker`

  Build                               Makefile using `cc`,
                                      `-Wall -Wextra -Werror`

  Library                             Libft is authorized
  -----------------------------------------------------------------------

## The two stacks and their operations

At the beginning, stack `a` contains the input values and stack `b` is
empty. The first element of each stack is its top.

  Operation   Meaning
  ----------- --------------------------------------------------------
  `sa`        Swap the first two elements of stack `a`
  `sb`        Swap the first two elements of stack `b`
  `ss`        Perform `sa` and `sb` together
  `pa`        Move the top element of `b` to the top of `a`
  `pb`        Move the top element of `a` to the top of `b`
  `ra`        Rotate `a` upward: its first element becomes its last
  `rb`        Rotate `b` upward: its first element becomes its last
  `rr`        Perform `ra` and `rb` together
  `rra`       Reverse-rotate `a`: its last element becomes its first
  `rrb`       Reverse-rotate `b`: its last element becomes its first
  `rrr`       Perform `rra` and `rrb` together

Operations that cannot affect a stack because it has too few elements,
or because a required source stack is empty, do nothing as described by
the subject.

## Strategy requirements

The complexity classes below refer to the number of **Push_swap
operations generated**, not simply to the theoretical complexity of a
familiar array-based sorting algorithm. Each strategy must be adapted to
the two-stack operation model and its claimed bound must be justified in
that model.

  ------------------------------------------------------------------------
  Strategy                        Required operation Purpose
                                          complexity 
  --------------------- ---------------------------- ---------------------
  Simple                                     `O(n²)` A baseline strategy;
                                                     examples in the
                                                     subject include
                                                     insertion-sort,
                                                     selection-sort,
                                                     bubble-sort
                                                     adaptations, or
                                                     min/max extraction

  Medium                                    `O(n√n)` An intermediate
                                                     strategy; examples
                                                     include chunk, block,
                                                     bucket, or
                                                     range-based
                                                     approaches

  Complex                               `O(n log n)` A more scalable
                                                     strategy; examples
                                                     include radix, merge,
                                                     quicksort, heap-sort,
                                                     or
                                                     binary-indexed-tree
                                                     adaptations

  Adaptive              Depends on measured disorder Selects an internal
                                                     method according to
                                                     how ordered the
                                                     initial stack already
                                                     is
  ------------------------------------------------------------------------

The subject gives these mandatory adaptive regimes:

  Initial disorder                   Required adaptive complexity
  -------------------------------- ------------------------------
  Low: disorder `< 0.2`                                   `O(n²)`
  Medium: `0.2 ≤ disorder < 0.5`                         `O(n√n)`
  High: disorder `≥ 0.5`                             `O(n log n)`

The README must explain why the chosen thresholds make sense, which
internal technique is used in each regime, and the upper-bound time and
space reasoning for those techniques. The exact techniques and rationale
are design decisions to be made and documented by the project team.

## Disorder metric

Disorder measures how far the initial order of stack `a` is from
ascending order. It is a value between `0` and `1`:

-   `0` means the stack is already sorted.
-   `1` means the stack is in the reverse of sorted order.
-   Values between them represent intermediate levels of disorder.

The subject defines disorder through pairs of values. Consider every
pair of positions `i` and `j`, where `i` comes before `j`. A pair is a
mistake when the earlier value is greater than the later value. Disorder
is the number of mistaken pairs divided by the total number of possible
pairs.

**Important:** disorder must be measured before any stack operations are
performed. The metric is mandatory and is used by the adaptive strategy.
The benchmark mode must report it as a percentage with two decimal
places.

## Program interface and output

The program accepts the integer arguments and an optional strategy
selector:

  Selector       Required behavior
  -------------- -----------------------------------------
  `--simple`     Force the simple `O(n²)` strategy
  `--medium`     Force the medium `O(n√n)` strategy
  `--complex`    Force the complex `O(n log n)` strategy
  `--adaptive`   Force the custom adaptive strategy
  No selector    Use the adaptive strategy by default

The selected strategy must work for every valid input, regardless of
input size or disorder.

The normal operation stream must be printed to **standard output**, with
exactly one operation per line and no extra text mixed into it. If no
parameters are supplied, the program must print nothing and return to
the prompt.

Invalid input must produce `Error` followed by a newline on **standard
error**. Examples of invalid input include non-integer arguments, values
outside the `int` range, and duplicate values.

The subject describes the goal as printing the smallest possible
operation sequence. Treat operation count as a central design and
measurement concern, not merely as a side effect of getting the stack
sorted.

## Benchmark mode

The optional `--bench` mode reports metrics after sorting. Its output
belongs on **standard error**, and it must appear only when the option
is present. The operation stream remains on standard output so that it
can still be piped into a checker.

The benchmark must report:

-   Initial disorder as a percentage, with two decimal places.
-   The strategy selected.
-   The theoretical complexity class of that strategy.
-   The total number of generated operations.
-   The count of every operation type: `sa`, `sb`, `ss`, `pa`, `pb`,
    `ra`, `rb`, `rr`, `rra`, `rrb`, and `rrr`.

### Performance targets

The subject gives the following targets for random inputs:

  -----------------------------------------------------------------------
         Input size      Minimum pass  Good performance         Excellent
                          requirement                         performance
  ----------------- ----------------- ----------------- -----------------
        100 numbers  Fewer than 2,000  Fewer than 1,500    Fewer than 700
                           operations                   

        500 numbers Fewer than 12,000  Fewer than 8,000  Fewer than 5,500
                           operations                   
  -----------------------------------------------------------------------

These targets are checked during evaluation using the provided checker.
They are performance targets in addition to the requirement that the
output correctly sorts the stack.

## Important concepts to understand

  -----------------------------------------------------------------------
  Concept                             What you should understand or
                                      investigate
  ----------------------------------- -----------------------------------
  Stack                               Top, bottom, size, and how a stack
                                      differs from an array or linked
                                      list

  Two-stack state                     How values are distributed between
                                      `a` and `b` during sorting

  Operation semantics                 The exact effect of all eleven
                                      operations, including combined
                                      operations

  Input parsing                       Argument formats, signs,
                                      whitespace, integer limits, and
                                      malformed values

  Validation                          Duplicate detection, overflow,
                                      empty input, and invalid strategy
                                      flags

  Integer representation              `int` limits and safe conversion
                                      from text

  Data structures                     Possible representations of the
                                      stacks and their trade-offs

  Algorithm design                    How each strategy makes progress
                                      toward sorted order

  Push_swap cost model                Why generated operations, not just
                                      CPU work, determine the required
                                      complexity

  Big-O                               Upper bounds, growth rates, and
                                      differences between `O(n²)`,
                                      `O(n√n)`, and `O(n log n)`

  Disorder                            Inversion pairs, total possible
                                      pairs, normalization, and edge
                                      cases

  Adaptive selection                  How disorder maps to the three
                                      required regimes

  Operation optimization              Combined rotations, direction
                                      choices, and avoiding unnecessary
                                      moves

  Correctness                         Whether every valid input ends with
                                      sorted `a` and empty `b`

  Benchmarking                        Counting operations, measuring
                                      disorder, and comparing strategies
                                      fairly

  Standard streams                    Keeping operations on stdout and
                                      diagnostics/benchmark information
                                      on stderr

  Memory management                   Ownership, allocation failures,
                                      cleanup, and avoiding leaks or
                                      invalid access

  Build system                        Makefile targets, dependencies, and
                                      avoiding unnecessary relinking

  Norm                                C code and all submitted files must
                                      comply with the 42 Norm
  -----------------------------------------------------------------------

## Build and execution instructions

The repository must contain a Makefile with at least these targets:

-   `$(NAME)` --- builds the required executable.
-   `all` --- builds the project.
-   `clean` --- removes object files.
-   `fclean` --- removes generated build outputs.
-   `re` --- performs a clean rebuild.

The Makefile must compile with `cc` and the flags
`-Wall -Wextra -Werror`, and must not relink unnecessarily. Global
variables are forbidden. The allowed external functions for the
mandatory program are `read`, `write`, `malloc`, `free`, and `exit`,
plus `ft_printf` or an equivalent implementation written by the
learners. Libft is authorized.

Once implemented, the expected usage patterns are:

-   Run `push_swap` with a list of integers.
-   Add one strategy selector to force a particular strategy.
-   Add `--bench` when benchmark metrics are required.
-   Pipe the operation output into the supplied checker to verify the
    result.

The exact command-line arrangement and parsing behavior should be
documented to match the implementation.

## Development roadmap

This is a planning guide, not a prescribed implementation. The order is
intended to make the project easier to reason about: establish
correctness before optimizing operation counts.

### 1. Understand the specification

-   [ ] Confirm the exact input format and the meaning of the first
    argument.
-   [ ] Understand the initial and required final states of both stacks.
-   [ ] Learn the effect and edge cases of all eleven operations.
-   [ ] Separate mandatory requirements from the optional bonus.
-   [ ] Agree on how the two learners will divide work and review each
    other's work.

### 2. Plan the program's foundations

-   [ ] Decide how the two stacks will be represented.
-   [ ] Decide what information the stack representation needs to
    maintain.
-   [ ] Map the major responsibilities of the program: parsing,
    validation, stack operations, strategy selection, sorting, output,
    and cleanup.
-   [ ] Decide how operation sequences will be represented or counted.
-   [ ] Identify ownership and memory-lifetime rules.

### 3. Define correctness before sorting

-   [ ] Establish what a valid integer argument looks like.
-   [ ] Identify all invalid-input cases that must be rejected.
-   [ ] Consider integer boundaries, signs, duplicates, and empty
    arguments.
-   [ ] Define the exact conditions that mean sorting has succeeded.
-   [ ] Consider already-sorted and very small inputs.

### 4. Establish and verify the stack operations

-   [ ] Reason through each operation independently.
-   [ ] Consider empty, one-element, and two-element stacks.
-   [ ] Consider how each operation changes stack size and element
    order.
-   [ ] Check that combined operations have the same effect as their
    component operations performed together.
-   [ ] Decide how operation output will stay consistent with the actual
    stack state.

### 5. Build a reliable baseline

-   [ ] Choose a simple strategy that fits the required `O(n²)`
    operation model.
-   [ ] Explain why it makes progress and why it terminates.
-   [ ] Test it on small inputs before larger ones.
-   [ ] Verify that it always leaves `a` sorted and `b` empty.
-   [ ] Measure its operation count rather than judging it only by
    whether it works.

### 6. Design the medium strategy

-   [ ] Select a suitable approach from the subject's examples or
    another justified design.
-   [ ] Work out how values are grouped or selected.
-   [ ] Reason about how values move between the two stacks.
-   [ ] Establish an upper bound of `O(n√n)` in generated operations.
-   [ ] Compare its operation count with the simple strategy on the same
    inputs.

### 7. Design the complex strategy

-   [ ] Select a suitable approach from the subject's examples or
    another justified design.
-   [ ] Determine what information the strategy needs about the values.
-   [ ] Understand how its phases transform the stacks.
-   [ ] Establish an upper bound of `O(n log n)` in generated
    operations.
-   [ ] Check correctness on different input sizes and arrangements.

### 8. Define the disorder calculation

-   [ ] Understand what counts as an inversion or mistaken pair.
-   [ ] Determine the total number of possible pairs.
-   [ ] Consider the zero-pair case and already-sorted/reverse-sorted
    inputs.
-   [ ] Confirm that the value is between `0` and `1`.
-   [ ] Ensure it is calculated from the original stack before any
    moves.

### 9. Design the adaptive strategy

-   [ ] Decide how the three disorder regimes will be handled.
-   [ ] Choose an internal technique for each regime.
-   [ ] Justify the thresholds and the choice of technique in each
    regime.
-   [ ] Verify the required complexity target for every regime in the
    Push_swap operation model.
-   [ ] Decide how boundary values such as exactly `0.2` and exactly
    `0.5` are classified.
-   [ ] Document the time and space upper bounds.

### 10. Integrate strategy selection

-   [ ] Define how strategy flags are recognized.
-   [ ] Ensure each flag forces its corresponding strategy.
-   [ ] Ensure adaptive is the default.
-   [ ] Consider missing, repeated, conflicting, or misplaced flags.
-   [ ] Verify that every strategy works regardless of input size or
    disorder.

### 11. Add benchmark mode

-   [ ] Decide how the selected strategy is identified for reporting.
-   [ ] Count the total operations and each individual operation type.
-   [ ] Format disorder as a percentage with two decimal places.
-   [ ] Keep benchmark information on stderr.
-   [ ] Keep the operation stream clean on stdout.
-   [ ] Confirm that benchmark output appears only when requested.

### 12. Test and measure

-   [ ] Test empty invocation, invalid input, duplicates, and integer
    boundaries.
-   [ ] Test already-sorted, reverse-sorted, nearly sorted, and random
    inputs.
-   [ ] Test small sizes and larger sizes.
-   [ ] Verify every generated sequence with the checker.
-   [ ] Repeat random tests; one successful run is not enough.
-   [ ] Record operation counts for 100 and 500 random numbers.
-   [ ] Compare strategies using the same input sets.
-   [ ] Investigate both incorrect results and unexpectedly high
    operation counts.

### 13. Finish the repository and prepare for evaluation

-   [ ] Check Norm compliance and compiler warnings.
-   [ ] Check allocation failures, cleanup paths, and memory leaks.
-   [ ] Confirm Makefile targets and that unnecessary relinking does not
    occur.
-   [ ] Complete the README's algorithm explanations and complexity
    arguments.
-   [ ] Record both learners' contributions and ensure both are
    repository contributors.
-   [ ] Ensure both learners can explain every part of the project.
-   [ ] Be prepared to make and explain a small change during
    evaluation.

## Bonus: checker

The optional bonus is a separate program named `checker`. It receives
the initial integer stack as arguments, then reads operation names from
standard input, one instruction per line. It executes those instructions
on the supplied stack.

After processing the instructions:

-   It prints `OK` if stack `a` is sorted in ascending order and stack
    `b` is empty.
-   It prints `KO` in every other non-error case.
-   It prints `Error` followed by a newline on standard error for
    invalid arguments or invalid/malformed instructions.

The subject says the bonus is assessed only after the mandatory part is
perfect, including passing all mandatory benchmarks. The bonus Makefile
rule is named `bonus`.

## Group work and evaluation

This is a group project for **exactly two learners**. Both learners must
contribute meaningfully and understand all implemented algorithms. Both
must be listed as repository contributors, and the README must clearly
describe each learner's contributions. Both learners must attend the
peer-evaluation defense and be able to explain any part of the code.

The evaluation may include a small requested modification to verify
practical understanding. Each learner should therefore understand the
reasoning behind the design, not only the part they personally
implemented.

## Resources

### Subject

-   The official Push_swap subject supplied with this project (version
    1.2). It defines the required operations, strategies, disorder
    metric, interface, benchmark targets, README requirements, and
    optional checker.

### Topics to study

-   Stack data structures and their operation costs.
-   Big-O notation and upper-bound analysis.
-   Sorting algorithms and adaptations to restricted data structures.
-   Inversion counting and normalized disorder.
-   C argument parsing, integer conversion, and memory management.
-   Standard input, standard output, and standard error.
-   Makefiles and the 42 Norm.

### Use of AI

The 42 subject asks learners to describe how AI was used, including the
tasks and project parts involved. Complete this section honestly before
submission. For example, record whether AI was used for understanding
the subject, exploring algorithm ideas, planning tests, reviewing
explanations, or documentation. Do not claim that a task was done
without AI if that is not accurate. Any AI-generated suggestion used in
the project must be reviewed, tested, understood, and be something the
learners can explain and take responsibility for.

## Algorithm design record --- complete during the project

Use this section to document the actual decisions once the strategies
have been designed and tested.

  --------------------------------------------------------------------------
  Strategy       Chosen         Why it was     Push_swap      Auxiliary
                 technique      selected       operation      space
                                               upper bound    
  -------------- -------------- -------------- -------------- --------------
  Simple         To be          To be          To be          To be
                 completed      completed      justified      completed

  Medium         To be          To be          To be          To be
                 completed      completed      justified      completed

  Complex        To be          To be          To be          To be
                 completed      completed      justified      completed

  Adaptive: low  To be          Explain        `O(n²)`        To be
  disorder       completed      threshold and  required       justified
                                choice                        

  Adaptive:      To be          Explain        `O(n√n)`       To be
  medium         completed      threshold and  required       justified
  disorder                      choice                        

  Adaptive: high To be          Explain        `O(n log n)`   To be
  disorder       completed      threshold and  required       justified
                                choice                        
  --------------------------------------------------------------------------

## Contributors

  Learner     Login        Contributions
  ----------- ------------ -----------------
  Learner 1   `<login1>`   To be completed
  Learner 2   `<login2>`   To be completed

------------------------------------------------------------------------

**Project principle:** correctness comes first; operation efficiency
comes next. Every strategy must produce a valid sorting sequence, and
every complexity claim must be supported by reasoning about the
Push_swap operations it actually generates.