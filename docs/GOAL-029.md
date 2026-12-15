# GOAL 029 — CVE-2021-1905 condition 2 with a fair start barrier

**Status:** COMPLETE — the fair-barrier race was won at iteration 29: both parent and child mapped the same entry.

## Research question

With a fair start barrier (both processes wait for each other before mapping)
and the child errno captured, can a forked child and the parent both map the
same entry concurrently through `kgsl_get_unmapped_area`?

## Bounded operations

1. Disposable static probe run once as the ADB `shell` domain.
2. Up to 256 iterations: allocate three pages, map, split, close one VMA
   (condition 1), reset a shared barrier page, `fork`, and have both sides
   increment and wait on the barrier before `mmap`ing the full allocation.
3. Record both results and the child errno; stop on the first double-success or
   any stop condition.
4. Cleanup: `munmap`, `GPUMEM_FREE_ID`, `close`, remove the probe.

## Risk, limits, and stop conditions

- Risk: HIGH — a won race can corrupt KGSL reference accounting and crash or
  reboot the device.
- Limits: 256 bounded iterations, one fork and one pair of mappings per
  iteration, no malformed input and no unbounded loop.
- Stop immediately on: oops/panic, reboot, hang, ADB disconnect, ANR, or any
  anomaly.

## Cleanup

Remove the probe binary and verify SELinux `Enforcing`, `/dev/kgsl-3d0`
presence, and boot state.

## Result — 2026-12-15

Iterations 0–28 reported `parent=1(0) child=0(16)` (the child was rejected with
`EBUSY`), and iteration 29 reported `parent=1(0) child=1(0)`: both the parent
and the child mapped the same allocation concurrently. The loop stopped
immediately. Post-test health remained normal and the probe was removed.

Interpretation: with a fair start barrier, the two-process race in
`kgsl_get_unmapped_area` was won on ABG366. Combined with GOAL 027 (condition
1), the full documented CVE-2021-1905 trigger — the state error plus the
cross-process race on the unlocked shared entry — is now reproduced. This
creates the precondition for a use-after-free but is not yet a privilege
primitive or root.
