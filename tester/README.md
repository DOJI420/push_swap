**MADE BY DOJI**
<div align="center">

```text
                  _                                    
  _ __  _   _ ___| |__    _____      ____ _ _ __  
 | '_ \| | | / __| '_ \  / __\ \ /\ / / _` | '_ \ 
 | |_) | |_| \__ \ | | | \__ \\ V  V / (_| | |_) |
 | .__/ \__,_|___/_| |_| |___/ \_/\_/ \__,_| .__/ 
 |_|                                       |_|    
```

**A relentless 136-case adversarial parser, boundary, and memory-leak test runner for `push_swap`.**

![Shell](https://shields.io)
![Language](https://shields.io)
![Valgrind](https://shields.io)
![Tests](https://shields.io)

</div>

---

## ⚡ Quick Start

Place `test_edges.sh` in the root of your `push_swap` repository alongside your compiled `./push_swap` binary.

```bash
# 1. Grant execution permissions
chmod +x test_edges.sh

# 2. Run the full functional & edge-case suite
./test_edges.sh

# 3. Run with full Valgrind memory leak & invalid read/write detection
./test_edges.sh -v
```

---

## 🖥️ Sample Output

```text
=== Running push_swap Edge Case & Leak Suite ===
[OK]   No arguments
[OK]   Empty string ""
[OK]   Spaces only "   "
[OK]   Signed zero duplicate: -0 +0
[OK]   Leading zeros INT_MAX
[OK]   64-bit wraparound to 1
[OK]   Non-breaking space (UTF-8)
[OK]   Emoji / high-bit ASCII
...
===================================
PASSED: [ 136 ] | FAILED!: [ 0 ]
===================================
```

---

## 🛡️ What Gets Tested?

`test_edges.sh` bombards `./push_swap` with **136 targeted edge cases** designed to break naive `ft_atoi`, `ft_split`, and stack-initialization routines:

| Category | Attack Vectors & Scenarios |
| :--- | :--- |
| **Whitespace & Empty Args** | No args, `""`, `"   "`, empty/space args sandwiched between numbers (`1 2 "" 3`), `\t`, `\n`, `\v`, `\f`, `\r` |
| **Signs & Zeros** | Bare `+`/`-`, `++1`, `--1`, `+-1`, `-+1`, `1-2`, `42+`, `-0 +0`, `0 -0`, `-00000`, `+00042` |
| **32-Bit & 64-Bit Limits** | Exact `INT_MAX` (`2147483647`), `INT_MIN` (`-2147483648`), `±1` overflows, leading-zero overflows, `uint32`/`int64` max, `2^64 + 1` wraparound (`18446744073709551617`) |
| **Sneaky Duplicates** | Classic duplicates, cross-argument duplicates (`"1 2" "3 2"`), signed zero twins (`+0 0 -0`), leading-zero twins (`00001 1`, `+00042 42`) |
| **Non-Digit Garbage** | Letters (`123a`, `a123`), floats (`1.5`, `0.0`), hex (`0x10`), scientific (`1e5`), underscores (`1_000`), UTF-8 NBSP (`\xc2\xa0`), emojis (`🔥`) |
| **Quoting & Stack Orders** | Multi-quoted strings, padded spaces, already-sorted lists, 2-element `sa` triggers, and 3- to 5-element unsorted permutations |

---

## 📐 Assertion Matrix

Every test strictly enforces `stdout` and `stderr` separation (capturing `stderr` in `/dev/shm/.ps_err` for speed):

| Assertion Tag | `stdout` Expectation | `stderr` Expectation | Purpose |
| :--- | :--- | :--- | :--- |
| **`ERROR`** | *(empty)* | `Error\n` | Invalid syntax, overflows, or duplicates |
| **`EMPTY`** | *(empty)* | *(empty)* | 0–1 elements or already sorted input |
| **`SA`** | `sa\n` | *(empty)* | 2-element swaps & top-two swap cases |
| **`NONEMPTY`** | `<instructions>\n` | *(empty)* | Unsorted stacks requiring operations |

> **Valgrind Mode (`-v`):** Runs every single test case through:
> ```bash
> valgrind --leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all --error-exitcode=42
> ```
> Any unfreed heap block—even on `Error` exits—flags a **`Valgrind leak/error detected!`** failure.

---

## ⚙️ Requirements

- **Bash** (`bash` 4.0+)
- **`/dev/shm`** writable tmpfs (standard on Linux)
- **`valgrind`** *(optional, required only for `-v`)*
