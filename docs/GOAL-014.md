# GOAL 014 — Exact ABG366 binary reproducibility

**Status:** COMPLETE — provenance and ELF inspection reproduced; fresh kernel-to-ELF reconstruction is explicitly `BLOCKED` by a missing local converter.

1. **Technical question:** Can the existing exact-kernel findings be reproduced from the locally available artifacts without repeating the full investigation?
2. **Existing evidence:** A recovered ABG366 ELF, prior boot-image/hash records, reconstructed KALLSYMS, and documented KGSL symbols exist outside public Git.
3. **Missing evidence:** An independently checked artifact/hash chain, tool inventory, minimal commands, and any unavailable source/artifact limitations.
4. **Scope and permitted operations:** Offline local inspection only; no device, raw firmware publication, or large re-download.
5. **Dependencies:** Existing local artifacts and analysis tools; none of the later goals can substitute for missing hashes.
6. **Concrete tasks:** Verify hashes, locate tools, reproduce symbol/identity checks, record provenance and assumptions, and list missing artifacts.
7. **Completion criteria:** A second local run yields the same relevant artifact identities and function names, or each failed check is explicitly marked `BLOCKED`.
8. **Expected deliverable:** Concise artifact provenance and reproducibility assessment.
9. **Terminal conditions:** `COMPLETE` when checks are independently reproduced; `BLOCKED` only for a specific unavailable artifact/tool; `UNRESOLVED` when identity is reproducible but binary equivalence remains uncertain.
## Results

| Check | Result | Evidence |
| --- | --- | --- |
| Archive identity | **VERIFIED** | Local `/tmp/ABG366.7z` MD5 `15d995f8f836d7d1f8f8f7c3d37c8ed6` matches the recorded public value. |
| Boot image identity | **VERIFIED** | `boot.img` SHA-256 `3118aacffdab6cd61c9a59067aa305c525e14cff77a20af986208e3b85d22c6e`; local size 32,507,904 bytes. |
| Kernel identities | **VERIFIED** | Compressed kernel SHA-256 `909e3e2777fb39882aebbe24cdfa1a03271ee61c9384ce4150d979dcd05dacef`; decompressed kernel SHA-256 `3fc20560a9d46408024597b0cf5657112082100913f53ca5e0084f587b4bba60`. |
| Recovered ELF identity | **VERIFIED** | AArch64 executable, SHA-256 `b9b9d03af086ce6dc9c1b81c1b365d64ab6b5f506e87506270feaf34c6912ca7`. |
| Target metadata | **VERIFIED** | Local strings contain `ABG366`, `BBB100-1`, `3.18.71-perf-ge4f181f`, and the 2018-08-30 build timestamp. |
| Relevant symbols | **VERIFIED** | `readelf` reproduces 128,492 symbol rows and the KGSL functions recorded in GOALS 003–010. |
| Fresh kernel-to-ELF reconstruction | **BLOCKED** | `vmlinux-to-elf` is not currently installed; the prior isolated-tool log records version 1.4.0 and the exact reconstruction procedure. |

## Minimal reproducible procedure

Keep the archive and extracted binary outside Git. Verify the archive MD5, list `img/boot.img` with `7z`, hash `boot.img`, `kernel.bin`, and `kernel.uncompressed`, inspect with `file`/`readelf`, and use `readelf -sW` to check the named symbols. A fresh KALLSYMS reconstruction requires the separately recorded `vmlinux-to-elf` 1.4.0 environment; it was not silently substituted with another tool.

## Limitations and next decision

The exact binary provenance and current recovered-ELF inspection are reproducible from local evidence. The missing converter prevents an independent end-to-end rebuild of the recovered ELF in this environment, so that check remains `BLOCKED`; it does not invalidate the already hashed artifact or permit claiming a source-equivalent kernel. GOAL 015 and GOAL 016 may proceed using the verified recovered ELF and documented public patch references.
