# Virtual Sensor Interface Spec

One CSV row is one reading from a simulated sensor. The first row is the heading, with fields in the order below.

| Field | Type / format | Required | Rule |
|---|---|---|---|
| sample_id | text, e.g. SAMPLE-0001 or SYN-0001 | yes | unique within a file |
| timestamp | ISO 8601 UTC, e.g. 2026-01-01T08:00:00Z | yes | date and time of the reading |
| sensor | text | yes | voltage, current or temperature |
| value | decimal number | yes | unit depends on sensor |
| threshold | decimal number | yes | same unit as value |
| status | text | yes | open, pending or closed |

## Units (assumed; the supplied files do not state them)
| sensor | unit |
|---|---|
| voltage | volts (V) |
| current | amperes (A) |
| temperature | degrees Celsius (°C) |

## Errors
A row that breaks a rule is rejected with a message. Missing values are never filled in.

## Not enforced by check.c
sample_id format and uniqueness, and timestamp format.
