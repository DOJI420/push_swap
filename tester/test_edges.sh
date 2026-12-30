#!/bin/bash

BIN="./push_swap"
PASS=0
FAIL=0

GREEN="\033[0;32m"
RED="\033[0;31m"
YELLOW="\033[0;33m"
NC="\033[0m"

USE_VALGRIND=0
[ "$1" = "-v" ] && USE_VALGRIND=1

if [ ! -x "$BIN" ]; then
	echo -e "${RED}Error: $BIN not found or not executable.${NC}"
	exit 1
fi

check_case() {
	local desc="$1"
	local expected="$2"
	shift 2

	local out err vg_ok=1
	exec 3< <( "$BIN" "$@" 2>/dev/shm/.ps_err )
	out=$(cat <&3)
	exec 3<&-
	err=$(cat /dev/shm/.ps_err)

	if [ $USE_VALGRIND -eq 1 ] && command -v valgrind >/dev/null 2>&1; then
		valgrind --leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all \
			--error-exitcode=42 "$BIN" "$@" >/dev/null 2>&1
		[ $? -eq 42 ] && vg_ok=0
	fi

	local ok=0
	case "$expected" in
		"ERROR")    [ -z "$out" ] && [ "$err" = "Error" ] && ok=1 ;;
		"EMPTY")    [ -z "$out" ] && [ -z "$err" ] && ok=1 ;;
		"SA")       [ "$out" = "sa" ] && [ -z "$err" ] && ok=1 ;;
		"NONEMPTY") [ -n "$out" ] && [ -z "$err" ] && ok=1 ;;
	esac

	if [ $ok -eq 1 ] && [ $vg_ok -eq 1 ]; then
		echo -e "${GREEN}[OK]${NC}   $desc"
		((PASS++))
	else
		echo -e "${RED}[FAIL]${NC} $desc"
		[ $ok -eq 0 ] && echo -e "       Expected: $expected | Got stdout: '$out' | stderr: '$err'"
		[ $vg_ok -eq 0 ] && echo -e "       ${YELLOW}Valgrind leak/error detected!${NC}"
		((FAIL++))
	fi
}

echo "=== Running push_swap Edge Case & Leak Suite ==="

# Empty & Whitespace
check_case "No arguments"                                             "EMPTY"
check_case "Empty string \"\""                                        "ERROR" ""
check_case "Spaces only \"   \""                                      "ERROR" "   "
check_case "Empty in middle: 1 2 \"\" 3"                              "ERROR" 1 2 "" 3
check_case "Spaces in middle: 1 2 \"   \" 3"                          "ERROR" 1 2 "   " 3
check_case "Tab character: \"1\\t2\""                                 "ERROR" $'1\t2'
check_case "Newline character: \"1\\n2\""                             "ERROR" $'1\n2'

# Signs & Zeros
check_case "Standalone signs: + -"                                    "ERROR" + -
check_case "Sign in middle: 1 + 2"                                    "ERROR" 1 + 2
check_case "Double plus: ++1"                                         "ERROR" ++1
check_case "Double minus: --1"                                        "ERROR" --1
check_case "Mixed signs: +-1"                                         "ERROR" +-1
check_case "Embedded minus: 1-2"                                      "ERROR" 1-2
check_case "Embedded plus: 1+2"                                       "ERROR" 1+2
check_case "Signed zero duplicate: -0 +0"                             "ERROR" -0 +0
check_case "Zero duplicate: 0 -0"                                     "ERROR" 0 -0
check_case "Leading zeros duplicate: 00001 1"                         "ERROR" 0000000000000000000000001 1
check_case "Leading zeros single: 00001"                              "EMPTY" 0000000000000000000000001

# Overflows & INT Limits
check_case "INT_MAX + 1: 2147483648"                                  "ERROR" 2147483648
check_case "INT_MIN - 1: -2147483649"                                 "ERROR" -2147483649
check_case "64-bit long overflow"                                     "ERROR" 999999999999999999999999999999
check_case "INT_MIN INT_MAX sorted"                                   "EMPTY" -2147483648 2147483647
check_case "INT_MAX INT_MIN unsorted"                                 "SA"    2147483647 -2147483648

# Valid Formatting & Sorting
check_case "Padded spaces sorted: \"  1   2  \""                      "EMPTY"    "  1   2  "
check_case "Padded spaces unsorted: \"  2   1  \""                    "SA"       "  2   1  "
check_case "Mixed quoting: 3 4 5 6\" \"0"                             "NONEMPTY" 3 4 5 "6 0"
check_case "Single positive: 42"                                      "EMPTY"    42
check_case "Single negative: -42"                                     "EMPTY"    -42
check_case "Already sorted: 1 2 3 4 5"                                "EMPTY"    1 2 3 4 5
check_case "Sorted prefix + duplicate: 1 2 3 2"                       "ERROR"    1 2 3 2
check_case "Two unsorted: 2 1"                                        "SA"       2 1
check_case "Three reverse: 3 2 1"                                     "NONEMPTY" 3 2 1

# Leading Zeros & INT_MAX / INT_MIN Boundary Tricks
check_case "Leading zeros INT_MAX"                                    "EMPTY"    0000000000000002147483647
check_case "Leading zeros INT_MIN"                                    "EMPTY"    -000000000000002147483648
check_case "Leading zeros INT_MAX + 1"                                "ERROR"    0000000000000002147483648
check_case "Leading zeros INT_MIN - 1"                                "ERROR"    -000000000000002147483649
check_case "Negative 64-bit long underflow"                           "ERROR"    -999999999999999999999999999999
check_case "Multiple zeros: 0 00 -000"                                "ERROR"    0 00 -000
check_case "Single negative zero: -0"                                 "EMPTY"    -0
check_case "Single positive zero: +0"                                 "EMPTY"    +0
# Tricky Character & Whitespace Separators
check_case "Vertical tab: \"1\\v2\""                                  "ERROR"    $'1\v2'
check_case "Form feed: \"1\\f2\""                                     "ERROR"    $'1\f2'
check_case "Carriage return: \"1\\r2\""                               "ERROR"    $'1\r2'
check_case "Trailing alpha: 123a"                                     "ERROR"    123a
check_case "Leading alpha: a123"                                      "ERROR"    a123
check_case "Decimal point: 1.5"                                       "ERROR"    1.5
check_case "Hexadecimal prefix: 0x10"                                 "ERROR"    0x10
check_case "Sign after space inside quotes"                           "ERROR"    "1 + 2"
check_case "Trailing sign: 42+"                                       "ERROR"    42+
check_case "Trailing minus: 42-"                                      "ERROR"    42-
check_case "Plus with leading zeros: +00042"                          "EMPTY"    +00042

# Quoted & Mixed-Argument Combinations
check_case "Multiple quoted strings"                                  "NONEMPTY" "3 1" "4 2"
check_case "Quoted duplicate across args"                             "ERROR"    "1 2" "3 2"
check_case "Quoted sorted across args"                                "EMPTY"    "1 2" "3 4" "5"
check_case "Empty inside multi-arg quotes"                            "ERROR"    "1 2" "" "3 4"
check_case "Spaces-only inside multi-arg"                             "ERROR"    "1 2" "    " "3 4"
check_case "Single char non-digit: a"                                 "ERROR"    a
check_case "Null-like string: \\0"                                    "ERROR"    '\0'

# 3-Element Permutations
check_case "3 elems: 1 3 2"                                           "NONEMPTY" 1 3 2
check_case "3 elems: 2 1 3"                                           "SA"       2 1 3
check_case "3 elems: 2 3 1"                                           "NONEMPTY" 2 3 1
check_case "3 elems: 3 1 2"                                           "NONEMPTY" 3 1 2

# 4 & 5 Element Boundary Patterns
check_case "4 elems reverse: 4 3 2 1"                                 "NONEMPTY" 4 3 2 1
check_case "5 elems reverse: 5 4 3 2 1"                               "NONEMPTY" 5 4 3 2 1
check_case "5 elems rotated: 2 3 4 5 1"                               "NONEMPTY" 2 3 4 5 1
check_case "5 elems negative mix"                                     "NONEMPTY" -10 50 -2147483648 0 2147483647
check_case "Duplicate at start & end: 5 1 2 5"                        "ERROR"    5 1 2 5

# Extreme Sign & Zero Combinations
check_case "01. Triple zero: 0 0 0"                                   "ERROR"    0 0 0
check_case "02. Signed zeros mixed: +0 0 -0"                          "ERROR"    +0 0 -0
check_case "03. Leading zeros negative zero: -00000"                  "EMPTY"    -00000
check_case "04. Leading zeros positive zero: +00000"                  "EMPTY"    +00000
check_case "05. Duplicate -000 and +000"                              "ERROR"    -000 +000
check_case "06. Bare plus inside quotes: \" + \""                     "ERROR"    " + "
check_case "07. Bare minus inside quotes: \" - \""                    "ERROR"    " - "
check_case "08. Space after minus: \"- 42\""                          "ERROR"    "- 42"
check_case "09. Space after plus: \"+ 42\""                           "ERROR"    "+ 42"
check_case "10. Plus before minus: \"+-0\""                           "ERROR"    "+-0"

# Integer Boundary & Overflow Precision
check_case "11. Exact INT_MAX: 2147483647"                            "EMPTY"    2147483647
check_case "12. Exact INT_MIN: -2147483648"                           "EMPTY"    -2147483648
check_case "13. Plus INT_MAX: +2147483647"                            "EMPTY"    +2147483647
check_case "14. Plus INT_MAX + 1: +2147483648"                        "ERROR"    +2147483648
check_case "15. Duplicate INT_MAX"                                    "ERROR"    2147483647 0 2147483647
check_case "16. Duplicate INT_MIN"                                    "ERROR"    -2147483648 0 -2147483648
check_case "17. INT_MAX with plus vs without"                         "ERROR"    +2147483647 2147483647
check_case "18. 21474836470 (10x INT_MAX)"                            "ERROR"    21474836470
check_case "19. -21474836480 (10x INT_MIN)"                           "ERROR"    -21474836480
check_case "20. 64-bit wraparound to 1"                               "ERROR"    18446744073709551617

# Hidden Invalid Tokens & Non-Digits
check_case "21. Asterisk wildcard char: '*'"                          "ERROR"    '*'
check_case "22. Slash character: 1/2"                                 "ERROR"    1/2
check_case "23. Comma separated: 1,2,3"                               "ERROR"    1,2,3
check_case "24. Semicolon separated: 1;2"                             "ERROR"    "1;2"
check_case "25. Underscore in number: 1_000"                          "ERROR"    1_000
check_case "26. Scientific notation: 1e5"                             "ERROR"    1e5
check_case "27. Floating point zero: 0.0"                             "ERROR"    0.0
check_case "28. Parentheses: (42)"                                    "ERROR"    "(42)"
check_case "29. Non-breaking space (UTF-8)"                           "ERROR"    $'1\xc2\xa02'
check_case "30. Emoji / high-bit ASCII"                               "ERROR"    "1 🔥 2"

# Complex Quoting & Multi-Argument Splits
check_case "31. Single number padded: \"   42   \""                   "EMPTY"    "   42   "
check_case "32. Negative padded: \"   -42   \""                       "EMPTY"    "   -42   "
check_case "33. Many spaces between: \"1      2\""                    "EMPTY"    "1      2"
check_case "34. Many spaces unsorted: \"2      1\""                   "SA"       "2      1"
check_case "35. Empty first arg: \"\" 1 2"                            "ERROR"    "" 1 2
check_case "36. Empty last arg: 1 2 \"\""                             "ERROR"    1 2 ""
check_case "37. Spaces first arg: \"   \" 1 2"                        "ERROR"    "   " 1 2
check_case "38. Spaces last arg: 1 2 \"   \""                         "ERROR"    1 2 "   "
check_case "39. Mixed valid & invalid in 1 quote"                     "ERROR"    "10 20 30a 40"
check_case "40. Duplicate inside single quote"                        "ERROR"    "10 20 10"

# Small-Stack & Adversarial Ordering Patterns
check_case "41. 2 negative sorted: -5 -2"                             "EMPTY"    -5 -2
check_case "42. 2 negative unsorted: -2 -5"                           "SA"       -2 -5
check_case "43. 3 negative reverse: -1 -2 -3"                         "NONEMPTY" -1 -2 -3
check_case "44. 4 sorted: 10 20 30 40"                                "EMPTY"    10 20 30 40
check_case "45. 4 only first two swapped: 2 1 3 4"                    "NONEMPTY" 2 1 3 4
check_case "46. 4 last two swapped: 1 2 4 3"                          "NONEMPTY" 1 2 4 3
check_case "47. 5 sorted with negatives"                              "EMPTY"    -100 -50 0 50 100
check_case "48. 5 zigzag: 1 5 2 4 3"                                  "NONEMPTY" 1 5 2 4 3
check_case "49. 5 max at start: 5 1 2 3 4"                            "NONEMPTY" 5 1 2 3 4

# Tricky Shell & Quote Combinations
check_case "51. Empty quotes glued to digit: 1\"\"2"                  "EMPTY"    1""2
check_case "52. Quotes around sign only: \"+\" 1"                     "ERROR"    "+" 1
check_case "53. Quotes around minus only: \"-\" 1"                    "ERROR"    "-" 1
check_case "54. Empty arg between quotes: \"1\" \"\" \"2\""           "ERROR" "1" "" "2"
check_case "55. Single space string: \" \""                           "ERROR"    " "
check_case "56. Tab inside valid numbers: \"1 2\t3\""                 "ERROR"    $'1 2\t3'
check_case "57. Backslash char: \\"                                   "ERROR"    '\'
check_case "58. Question mark char: ?"                                "ERROR"    '?'
check_case "59. Tilde char: ~1"                                       "ERROR"    '~1'
check_case "60. Dollar sign: \$1"                                     "ERROR"    '$1'

# Sign & Zero Variations
check_case "61. Plus zero and negative int: +0 -1"                    "SA"       +0 -1
check_case "62. Minus zero and positive int: -0 1"                    "EMPTY"    -0 1
check_case "63. Double zero with plus: +00 +0"                        "ERROR"    +00 +0
check_case "64. Double zero with minus: -00 -0"                       "ERROR"    -00 -0
check_case "65. Sign separated by tab: \"-\t1\""                      "ERROR"    $'-\t1'
check_case "66. Plus followed by space: \"+ 0\""                      "ERROR"    "+ 0"
check_case "67. Minus followed by space: \"- 0\""                     "ERROR"    "- 0"
check_case "68. Triple sign: +++1"                                    "ERROR"    +++1
check_case "69. Triple minus: ---1"                                   "ERROR"    ---1
check_case "70. Minus then plus: -+1"                                 "ERROR"    -+1

# Overflow & Extreme Number Patterns
check_case "71. INT_MAX + 2: 2147483649"                              "ERROR"    2147483649
check_case "72. INT_MIN - 2: -2147483650"                             "ERROR"    -2147483650
check_case "73. Max uint32: 4294967295"                               "ERROR"    4294967295
check_case "74. Max uint32 + 1: 4294967296"                           "ERROR"    4294967296
check_case "75. Max int64: 9223372036854775807"                       "ERROR"    9223372036854775807
check_case "76. Min int64: -9223372036854775808"                      "ERROR"    -9223372036854775808
check_case "77. Negative leading zeros duplicate"                     "ERROR"    -00042 -42
check_case "78. Positive leading zeros duplicate"                     "ERROR"    +00042 42
check_case "79. INT_MIN with plus sign: +2147483648"                  "ERROR"    +2147483648
check_case "80. Valid INT_MAX & INT_MIN with zeros"                   "SA"       002147483647 -002147483648

# Adversarial Small-Stack Orders
check_case "81. 4 elems: 3 4 1 2"                                     "NONEMPTY" 3 4 1 2
check_case "82. 4 elems: 4 1 2 3"                                     "NONEMPTY" 4 1 2 3
check_case "83. 4 elems: 2 3 4 1"                                     "NONEMPTY" 2 3 4 1
check_case "84. 5 elems: 3 5 1 4 2"                                   "NONEMPTY" 3 5 1 4 2
check_case "85. 5 elems: 4 2 5 1 3"                                   "NONEMPTY" 4 2 5 1 3


echo "==================================="
echo -e "PASSED: [ ${GREEN}$PASS${NC} ] | FAILED!: [ ${RED}$FAIL${NC} ]"
echo "==================================="
