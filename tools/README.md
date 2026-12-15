# Disposable diagnostic probes

Original, sanitized probe sources used for bounded on-device KGSL observations
on the owner's BlackBerry KEYone BBB100-1 / ABG366. No third-party exploit
code is included and no device identifiers are present.

- `goal024-probe.c` — GOAL 024: one allocation, one mapping, one `fork`, and
  one post-exit second mapping of the same allocation.
- `goal025-probe.c` — GOAL 025: bounded cross-process close/map race (up to 128
  iterations).
- `goal026-probe.c` — GOAL 026: bounded SVM range/overlap acceptance probe.
- `goal027-probe.c` — GOAL 027: split mapping plus close/re-map (condition 1).
- `goal028-probe.c` — GOAL 028: two-process close/map race attempt (condition 2).
- `goal029-probe.c` — GOAL 029: fair-barrier two-process race (condition 2 won).
- `goal030-probe.c` — GOAL 030: free-before-close UAF trigger attempt.
- `goal031-probe.c` — GOAL 031: multi-racer UAF trigger attempt.

Both build as static-pie AArch64 executables with
`aarch64-linux-gnu-gcc -static-pie -O2 -Wall`. They are diagnostics, not
exploits: the recorded results returned `-EBUSY`, and no root or privilege
change was demonstrated.
