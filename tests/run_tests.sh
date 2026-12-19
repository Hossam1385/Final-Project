#!/usr/bin/env bash
set -u

BIN="./build/linux_sim"
PASS=0
FAIL=0

if [ ! -f "$BIN" ]; then
    echo "Error: $BIN not found. Run cmake --build build first."
    exit 1
fi

run_shell() {
    local input="$1"
    printf "%b" "$input" | "$BIN" 2>&1 | sed 's/ali@linux-sim:[^$]*\$ //g'
}

assert_contains() {
    local name="$1"
    local input="$2"
    local expected="$3"
    local out
    out=$(run_shell "$input")
    if echo "$out" | grep -Fq "$expected"; then
        echo "PASS: $name"
        PASS=$((PASS + 1))
    else
        echo "FAIL: $name (expected: $expected)"
        FAIL=$((FAIL + 1))
    fi
}

assert_not_contains() {
    local name="$1"
    local input="$2"
    local forbidden="$3"
    local out
    out=$(run_shell "$input")
    if echo "$out" | grep -Fq "$forbidden"; then
        echo "FAIL: $name (should not contain: $forbidden)"
        FAIL=$((FAIL + 1))
    else
        echo "PASS: $name"
        PASS=$((PASS + 1))
    fi
}

# --- Core commands ---
assert_contains "pwd shows home path" "pwd\nexit\n" "/home/ali"
assert_contains "cd changes directory" "cd Documents\npwd\nexit\n" "/home/ali/Documents"
assert_contains "cd .. goes to parent" "cd Documents\ncd ..\npwd\nexit\n" "/home/ali"
assert_contains "ls lists Documents" "ls\nexit\n" "Documents"
assert_contains "ls -a shows .bashrc" "ls -a\nexit\n" ".bashrc"
assert_contains "ls -a shows .hidden" "ls -a\nexit\n" ".hidden"
assert_contains "ls -l shows size 4096" "ls -l\nexit\n" "4096"
assert_contains "file detects cpp source" "cd Documents\nfile main.cpp\nexit\n" "main.cpp: C++ source, ASCII text"
assert_contains "file detects text file" "cd Documents\nfile notes.txt\nexit\n" "notes.txt: ASCII text"
assert_contains "file detects empty file" "file main.cpp\nexit\n" "main.cpp: empty"
assert_contains "mv renames file" "mv a.txt renamed.txt\nls\nexit\n" "renamed.txt"
assert_contains "nano saves new file on :wq" "nano newtest.txt\nhello\n:wq\nfile newtest.txt\nexit\n" "newtest.txt: ASCII text"
assert_not_contains "nano :q does not create file" "nano ghost.txt\n:q\nls\nexit\n" "ghost.txt"

# --- Wildcards ---
assert_contains "wildcard * matches cpp" "ls *.cpp\nexit\n" "main.cpp"
assert_contains "wildcard ? matches single char" "ls ?.txt\nexit\n" "a.txt"
assert_contains "wildcard [] matches set" "ls [ab].txt\nexit\n" "b.txt"
assert_not_contains "wildcard [!] excludes char" "ls [!a]*.txt\nexit\n" "a.txt"

# --- Error handling ---
assert_contains "cd to file reports error" "cd notes.txt\nexit\n" "notes.txt: Not a directory"
assert_contains "exit with argument reports error" "exit extra\nexit\n" "too many arguments"
assert_contains "unknown command reports error" "unknowncmd\nexit\n" "command not found"
assert_contains "BigDash-color enables ANSI color" "BigDash-color on\nls\nexit\n" $'\033['
assert_not_contains "default output has no ANSI color" "ls\nexit\n" $'\033['
assert_contains "BigDash-color invalid arg reports error" "BigDash-color maybe\nexit\n" "invalid argument"
echo "----------------------------------------"
echo "Total: $((PASS + FAIL)) | Passed: $PASS | Failed: $FAIL"
[ "$FAIL" -eq 0 ]