# BlackBerry KEYone BBB100-1 Security Research

Research into the feasibility of **temporary root from the running Android environment** on a BlackBerry KEYone **BBB100-1**, without unlocking the bootloader or permanently modifying firmware.

**Status (2026-12-09): Initial public-source review completed. No root has been demonstrated or verified on the project's BBB100-1.** The exact firmware and kernel build of the target device are not yet recorded.

## Project documents

- [GOAL 001](GOAL.md) — objective, progress, blockers, and completion criteria.
- [Agent instructions](AGENTS.md) — operational boundaries for autonomous work.
- [Device profile](docs/device.md) — owner-reported properties and missing verification.
- [Research findings](docs/findings.md) — public evidence and applicability assessments.
- [Decisions](docs/decisions.md) — important project decisions.

## Scope

This repository is for **device security research only**. The Rust Shell, launcher, custom operating system, and application UI belong in a separate project.

Related public research exists for **BBB100-2** and **BBB100-3**, but findings for another variant or firmware do **not** establish exploit compatibility with BBB100-1. See [findings](docs/findings.md).

## Safety and publication

Only validated, non-sensitive material is committed to public `main`. Physical-device exploitation, destructive testing, firmware flashing, and bootloader modifications require explicit authorization. Do not publish secrets, device identifiers, private firmware dumps, or unreviewed actionable vulnerability material.

Research reports should distinguish **vendor-confirmed advisories**, **third-party reports**, **local observations**, and **unverified hypotheses**.
