# Clean Build Verification

Date: 2026-12-21

## Source Baseline

Commit: 0eb1f1f896f5ea531e47a6f8d70633c372fbd1b2

The tracked source tree was extracted using git archive.
The locally developed PrepareLibProf.sh script was added
to the verification workspace.

## Results

| Target | Result |
|---|---|
| libprof | PASS |
| NativeProbe | PASS |
| CppProbe | PASS |
| FileTest | PASS |
| FileWrite | PASS |
| PerformanceProbe | PASS |
| Artifact validation | PASS |
| Git ignore validation | PASS |

Overall result: PASS

## Observations

- All five G3A artifacts were generated.
- SHA-256 checksums were recorded.
- libprof generated headers matched across two builds.
- libprof static archive checksums differed across builds.
- The cause of the archive checksum difference is unverified.
- CMake CMP0177 developer warnings did not prevent compilation.

## Limitations

This verification reused the installed WSL toolchain.
Fresh toolchain installation, bit-for-bit reproducibility,
and execution of the rebuilt artifacts on physical hardware
were not verified.

Generated binaries are not committed to the repository.
