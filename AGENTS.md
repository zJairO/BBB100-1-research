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

## Execution Reliability

- **Verify tool outputs**: After each tool call, check the exit code and, if applicable, confirm that the output matches expected patterns or non-empty results. Do not proceed if verification fails.
- **Minimal retries**: Retry a failing command no more than twice before documenting the issue and pausing the current goal.
- **Keep logs concise**: Record only essential information needed for verification or debugging; avoid storing large payloads or sensitive identifiers.
- **Error handling**: On error, log the command, exit status, and a short description. Do not attempt arbitrary workarounds; instead, pause and seek clarification or additional permissions.
- **No hidden state**: Ensure that any temporary files or environment changes are cleaned up or documented to prevent side‑effects between steps.

These practices help maintain reproducibility, traceability, and safety throughout the development lifecycle.

## Require explicit approval

- Running any exploit or active fuzzing on the physical phone.
- Firmware flashing, EDL, partition or bootloader changes.
- Destructive, persistence-oriented, or device-instability-prone operations.
- Publicly releasing sensitive dumps, private identifiers, credentials, unreviewed exploit code, or unpublished actionable vulnerability details.

Do not copy third-party exploit source into this public repository by default. Use links and high-level assessments instead. Keep sensitive material outside Git or in ignored local paths.

Direct-`main` authorization never overrides these restrictions.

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
