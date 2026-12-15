# BlackBerry KEYone BBB100-1 Security Research

Research into the feasibility of **temporary root from the running Android environment** on a BlackBerry KEYone **BBB100-1**, without unlocking the bootloader or permanently modifying firmware.

**Status (2026-12-15):** The KGSL route is **APPLICATION-REACHABLE** and the normal permission-correct VMA lifecycle is now verified under the observed conditions, but temporary-root feasibility remains **UNRESOLVED**: Phase II verified artifact hashes and strengthened function-level patch-state assessments, while no race, exploitability, privilege impact, or temporary root has been demonstrated. Target build: **ABG366**, Android **8.1.0**, kernel **3.18.71-perf-ge4f181f**, security patch **2018-09-01**.

## Project documents

- [GOAL 001](GOAL.md) — objective, progress, blockers, and completion criteria.
- [GOAL 003](docs/GOAL-003.md) — KGSL application reachability and exact VA/SVM reconstruction.
- [GOAL 004](docs/GOAL-004.md) — exact KGSL mapping and VMA semantics.
- [GOAL 005](docs/GOAL-005.md) — vulnerability and mitigation evidence matrix.
- [GOAL 006](docs/GOAL-006.md) — alternative-route assessment.
- [GOAL 007](docs/GOAL-007.md) — bounded validation proposal and authorization gate.
- [GOAL 008](docs/GOAL-008.md) — consolidated technical assessment.
- [GOAL 009](docs/GOAL-009.md) — one bounded KGSL allocation/VMA validation result.
- [GOAL 010](docs/GOAL-010.md) — offline permission assessment and gated validation proposal.
- [GOAL 011](docs/GOAL-011.md) — permission-correct VMA test gate.
- [GOAL 012](docs/GOAL-012.md) — conditional KGSL feasibility decision.
- [GOAL 013](docs/GOAL-013.md) — research direction and root-feasibility decision.
- [ROADMAP 014–018](docs/ROADMAP-014-018.md) — Phase II dependency order and checkpoints.
- [GOAL 014](docs/GOAL-014.md) — exact-binary reproducibility.
- [GOAL 015](docs/GOAL-015.md) — CVE-2021-1905 patch audit.
- [GOAL 016](docs/GOAL-016.md) — CVE-2020-11261 patch audit.
- [GOAL 017](docs/GOAL-017.md) — independent evidence audit.
- [GOAL 018](docs/GOAL-018.md) — feasibility decision.
- [GOAL 019](docs/GOAL-019.md) — runtime evidence consolidation.
- [GOAL 020](docs/GOAL-020.md) — CVE-2021-1905 security assessment.
- [GOAL 021](docs/GOAL-021.md) — CVE-2020-11261 SVM assessment.
- [GOAL 022](docs/GOAL-022.md) — consolidated technical decision.
- [GOAL 023](docs/GOAL-023.md) — exact source and patch discovery.
- [GOAL 024](docs/GOAL-024.md) — CVE-2021-1905 bounded fork/VMA observation.
- [GOAL 025](docs/GOAL-025.md) — CVE-2021-1905 cross-process close/map race.
- [GOAL 026](docs/GOAL-026.md) — CVE-2020-11261 SVM range/overlap probe.
- [GOAL 027](docs/GOAL-027.md) — CVE-2021-1905 condition 1 (split mapping).
- [GOAL 028](docs/GOAL-028.md) — CVE-2021-1905 condition 2 (two-process race).
- [GOAL 029](docs/GOAL-029.md) — CVE-2021-1905 race won (fair barrier).
- [GOAL 030](docs/GOAL-030.md) — CVE-2021-1905 UAF trigger attempt.
- [GOAL 031](docs/GOAL-031.md) — CVE-2021-1905 multi-racer UAF trigger.
- [CVE-2021-1905 root-cause review](docs/analysis/CVE-2021-1905-root-cause-review.md) — defensive upstream RCA, patch invariants, lifecycle accounting, mitigations, and ABG366 relevance.
- [Agent instructions](AGENTS.md) — operational boundaries for autonomous work.
- [Device profile](docs/device.md) — sanitized owner-provided ADB properties and remaining unknowns.
- [Research findings](docs/findings.md) — public evidence and applicability assessments.
- [Decisions](docs/decisions.md) — important project decisions.

## Scope

This repository is for **device security research only**. The Rust Shell, launcher, custom operating system, and application UI belong in a separate project.

Related public research exists for **BBB100-2** and **BBB100-3**, but findings for another variant or firmware do **not** establish exploit compatibility with BBB100-1. See [findings](docs/findings.md).

## Safety and publication

Only validated, non-sensitive material is committed to public `main`. The owner granted standing authorization on 2026-12-15 for documented, bounded physical testing on their own BBB100-1. Each test must be recorded with scope, outcome, cleanup, and device-health checks under `AGENTS.md`. Destructive, irreversible, persistent-system, or out-of-scope operations still require separate approval. Do not publish secrets, device identifiers, private firmware dumps, or unreviewed actionable vulnerability material.

Research reports should distinguish **vendor-confirmed advisories**, **third-party reports**, **local observations**, and **unverified hypotheses**.
