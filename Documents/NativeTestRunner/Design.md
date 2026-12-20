# NativeTestRunner Design

## Architecture

- Implementation language: C++17
- Core is independent of gint and libprof.
- Presentation and platform-specific operations are separated.
- Existing probe projects remain unchanged.

## Core Components

| Component | Responsibility |
|---|---|
| TestStatus | Individual test status |
| TestCase | Test identity and execution function |
| TestResult | Individual test outcome |
| RunSummary | Aggregated execution results |
| TestRunner | Validation, execution and aggregation |

## Execution Policy

- Execute tests in registration order.
- Validate the entire suite before invoking any test.
- Continue execution after individual test failures.
- Clear the result buffer before each execution.
- Use caller-provided result storage.
- Avoid dynamic memory allocation in Core.

## Verdict Priority

1. ERROR
2. FAIL
3. INCOMPLETE
4. PASS

A skipped test must not be treated as passed.
An empty test suite is a configuration error.

## Contracts and Limitations

- Test callbacks must be noexcept.
- Result strings are non-owning references.
- Referenced strings must outlive the execution results.
- Expected and actual values are optional signed 32-bit integers.
- Recovery from crashes and hangs is not implemented.
- Hardware-specific behavior requires physical device verification.

## Development Steps

| Step | Purpose |
|---|---|
| TR-01 | Core design |
| TR-02 | Core implementation and host-side tests |
| TR-03 | Device presentation and input |
| TR-04 | Native C++ and STL test cases |
| TR-05 | File system test cases |
| TR-06 | Performance measurement |
| TR-07 | CSV result persistence |
| TR-08 | Device integration verification |
