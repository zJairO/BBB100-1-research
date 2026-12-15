# Agent instructions

This repository is **BBB100-1 security research only**. Do not implement a Rust Shell, launcher, alternate OS, or unrelated apps here.

## Working conventions

- Work in English in source files, documentation, commits, and reports.
- Prefer the smallest verifiable task. Remove unnecessary code, files, and abstractions.
- Use existing inspection and analysis tools before writing utilities. Prefer Rust for new tools where practical.
- Commit and push validated, non-sensitive changes directly to `main`. No `dev` branch.
- Record significant outcomes, sources, exact versions, and unresolved questions without duplicating material.
- Distinguish vendor bulletins, third-party claims, own observations, and hypotheses. Do not invent CVEs, proof, device properties, or exploit compatibility.
- Avoid claiming to have inspected the developer's local ThinkTosh files or attached a device unless access was actually available.

## Authorized routine actions

Public documentation research; repository maintenance; local static analysis; safe tool development; compilation/tests in an isolated environment; verified public commits and direct pushes.

Read-only ADB interrogation is authorized **only when the current task needs the phone**. Review output for identifiers before storage.

## Standing owner authorization — physical target research (2026-12-15)

The owner explicitly authorizes **physical security research tests on their own BlackBerry KEYone BBB100-1 / ABG366**, including normal ADB diagnostics, disposable application probes, valid KGSL operations, and **bounded active security validation** where justified by a documented hypothesis. This standing authorization applies to current and future research GOALs on this exact device. A new owner permission request is **not required for each controlled, non-destructive test**, including the permission-correct GOAL 011 VMA test. Authorization is not proof that a test is technically safe or that root is feasible.

Before **every** physical test, document the specific research question, affected device/build, expected operations, risk level, attempt/time bounds, stop conditions, and cleanup. Confirm the exact connected device, usable ADB, its baseline state, and a practical backup/recovery plan appropriate to the risk. Prefer the smallest reproducible operation; do not run unattended stress loops or silently widen a test after a failure.

During testing, stop upon any unexpected crash, hang, reboot, disconnection, kernel warning, cross-process impact, or indication of data loss. Record the result and investigate offline before considering any new physical attempt.

After **every** physical test — successful, negative, aborted, or inconclusive — update the relevant `docs/GOAL-NNN.md` with the date, sanitized device and app context, authorization scope, exact test limits, observations, cleanup, post-test health, and remaining uncertainty. Record meaningful conclusions in `docs/findings.md` and decisions in `docs/decisions.md`. Do not publish private identifiers, raw sensitive logs, payloads, or unreviewed exploit details. Never claim a test was run when it was only prepared.

This standing approval supersedes earlier per-test `WAITING_FOR_APPROVAL` language **only for controlled tests within this scope**. It does not authorize unsafe expansion of a previously bounded test or operations on another device.

## Execution Reliability

- **Verify tool outputs**: After each tool call, check the exit code and, if applicable, confirm that the output matches expected patterns or non-empty results. Do not proceed if verification fails.
- **Minimal retries**: Retry a failing command no more than twice before documenting the issue and pausing the current goal.
- **Keep logs concise**: Record only essential information needed for verification or debugging; avoid storing large payloads or sensitive identifiers.
- **Error handling**: On error, log the command, exit status, and a short description. Do not attempt arbitrary workarounds; instead, pause and seek clarification or additional permissions.
- **No hidden state**: Ensure that any temporary files or environment changes are cleaned up or documented to prevent side‑effects between steps.

These practices help maintain reproducibility, traceability, and safety throughout the development lifecycle.

## Separately protected actions

Standing physical-test authorization does **not** extend to:

- Firmware flashing, EDL, bootloader unlocking, partition writes, factory resets, or intentional data erasure.
- Persistent root installation, security-policy changes, or other permanent system modifications.
- Unbounded fuzzing, uncontrolled crash loops, deliberate device damage, or operations with a material risk of irreversible loss.
- Testing unrelated devices, third-party accounts, or accessing private user data outside the research scope.
- Public release of private dumps, credentials, identifiers, unpublished actionable vulnerabilities, or unreviewed exploit material.

These require a **separate, specific owner decision**. Do not copy third-party exploit source into this public repository by default. Use links and high-level assessments instead. Keep sensitive material outside Git or in ignored local paths. Direct-`main` authorization never overrides these restrictions.

## Maintain

- `GOAL.md` — current objective, verified progress, blockers, and next action.
- `docs/device.md` — device-reported profile only once actually collected.
- `docs/findings.md` — evidence and compatibility assessment with source URLs.
- `docs/decisions.md` — brief important decisions.
- `README.md` — concise project overview and links.

At the end of each finite work session, report actual files changed, checks performed, commit SHA/push status, outstanding blockers, and next smallest action. Do not claim background execution.
## Git SSH Configuration

This repository is configured to use SSH exclusively for all GitHub operations. The following rules are enforced:
1. The remote `origin` is set to `git@github.com:zJairO/BBB100-1-research.git`.
2. The Git configuration contains `url.git@github.com:.insteadof=https://github.com/` to rewrite any HTTPS URL to SSH.
3. No Git operations may use HTTPS; if an HTTPS URL is detected, it is automatically rewritten to SSH.
4. GitHub tokens or passwords are never requested or used.
5. All commits are made directly to `main` without force-push.
6. After each meaningful commit, the changes are pushed to `origin`.
7. The remote SHA is verified against the local SHA before confirming a successful publication.
