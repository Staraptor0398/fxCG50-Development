# Build Environment

## Baseline

Verified on 2026-12-21.

Target: CASIO fx-CG50
Host: WSL2 / Ubuntu 26.04.1 LTS

## Toolchain

| Component | Version |
|---|---|
| GCC | 14.1.0 |
| G++ | 14.1.0 |
| GNU Binutils | 2.42 |
| CMake | 4.2.3 |

## Dependency Source Revisions

Repository host: https://git.planet-casio.com/

| Repository | Revision | Commit SHA |
|---|---|---|
| Lephenixnoir/GiteaPC | 1.1-16-g4580b0f | 4580b0faa9c6caf730092555c3db2b23ed784fff |
| Lephenixnoir/OpenLibm | 0.7.5-sh3eb-2 | 9828d2e3f265a882af6a5bba8ffe6a00c3eeb8d7 |
| Lephenixnoir/fxsdk | 2.11.0 | 09e2cf5fdab8d529217203a9a97a93facaa57311 |
| Lephenixnoir/gint | 2.11.0 | badbd0fd2bd8ac796fd55d49b93691741bd8a139 |
| Lephenixnoir/libprof | 2.4.0 | c0d5b053d91aefd6f7854475cd56e4a1c6d07387 |
| Lephenixnoir/sh-elf-binutils | 2.42-4-ga963554 | a963554d12c0236ee10c7545daa4c422bf107de6 |
| Lephenixnoir/sh-elf-gcc | 14.1.0-2-gfdbc1be | fdbc1be7a84e88f45f9b768b7428ff33b77eb9bb |
| Vhex-Kernel-Core/fxlibc | 1.5.1 | e2f458fa3d88d11b0685ae66d267730980eb65ca |

## Dependency Management

- Record exact dependency source revisions.
- Do not update dependencies during baseline verification.
- Exclude locally built third-party libraries from Git.
- Verify application compatibility before updating dependencies.

## Verification Limitations

Source revisions and installed tool versions have been recorded.
Installed binary provenance and clean-environment reproducibility
have not yet been independently verified.
