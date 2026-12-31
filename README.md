# Task 01: Define interfaces (simulated sensor monitor)

## Files
- interface-spec.md: the interface specification (main deliverable)
- check.c: validator
- practice-data.csv: supplied input, unchanged
- test.csv: synthetic test cases
- synthetic-data.csv: 25 extra synthetic rows
- output.txt: program output
- validation-template.csv: test results

## Run
Keep all files in one folder. In Dev-C++, open check.c and press F11.
With GCC: `gcc -std=c99 -Wall -Wextra check.c -o check`, then run `./check`.

## Workflow
CSV input -> check.c -> ACCEPTED or REJECTED per row -> output.txt

## Assumptions
- Units (V, A, °C) are assumed.
- Allowed sensor and status words are those seen in the practice data.

## Limitations
- No real hardware.
- sample_id format, uniqueness and timestamp format are not checked.
- No range limits and no alarm logic.
- Extra columns are ignored; text such as "nan" or "inf" passes as a number.
- Lines are expected to be under 255 characters.
