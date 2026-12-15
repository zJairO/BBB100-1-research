# GOAL 014 — Exact ABG366 binary reproducibility

**Status:** PLANNED

1. **Technical question:** Can the existing exact-kernel findings be reproduced from the locally available artifacts without repeating the full investigation?
2. **Existing evidence:** A recovered ABG366 ELF, prior boot-image/hash records, reconstructed KALLSYMS, and documented KGSL symbols exist outside public Git.
3. **Missing evidence:** An independently checked artifact/hash chain, tool inventory, minimal commands, and any unavailable source/artifact limitations.
4. **Scope and permitted operations:** Offline local inspection only; no device, raw firmware publication, or large re-download.
5. **Dependencies:** Existing local artifacts and analysis tools; none of the later goals can substitute for missing hashes.
6. **Concrete tasks:** Verify hashes, locate tools, reproduce symbol/identity checks, record provenance and assumptions, and list missing artifacts.
7. **Completion criteria:** A second local run yields the same relevant artifact identities and function names, or each failed check is explicitly marked `BLOCKED`.
8. **Expected deliverable:** Concise artifact provenance and reproducibility assessment.
9. **Terminal conditions:** `COMPLETE` when checks are independently reproduced; `BLOCKED` only for a specific unavailable artifact/tool; `UNRESOLVED` when identity is reproducible but binary equivalence remains uncertain.
10. **Next decision:** Proceed to exact patch audits only after the reproducibility boundary is recorded.
