#!/usr/bin/env bash
# Runs every tests/cases/*.forge program and compares its stdout with the
# matching .out file. An optional .code file holds the expected exit status
# (default 0).
#
# Usage: tests/run_tests.sh [path/to/forge]
set -u

here="$(cd "$(dirname "$0")" && pwd)"
forge="${1:-$here/../build/forge}"
pass=0
fail=0

for src in "$here"/cases/*.forge; do
    name="$(basename "$src" .forge)"
    expected_out="$here/cases/$name.out"
    expected_code=0
    [ -f "$here/cases/$name.code" ] && expected_code="$(cat "$here/cases/$name.code")"

    actual_out="$("$forge" "$src" 2>/dev/null)"
    actual_code=$?

    if [ "$actual_out" == "$(cat "$expected_out")" ] && [ "$actual_code" -eq "$expected_code" ]; then
        pass=$((pass + 1))
    else
        fail=$((fail + 1))
        echo "FAIL $name (exit $actual_code, expected $expected_code)"
        diff <(echo "$actual_out") "$expected_out" | sed 's/^/    /'
    fi
done

echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
