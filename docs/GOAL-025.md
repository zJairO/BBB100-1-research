# GOAL 025 — CVE-2021-1905 cross-process close/map race

**Status:** COMPLETE — 128 bounded cross-process iterations all returned `-EBUSY`; the race did not manifest and no anomaly was observed.

## Research question

Does the ABG366 KGSL driver allow a second mapping of the same allocation to
succeed while the first mapping's VMA is being closed in a forked child, due to
the missing lock around the shared `memdesc.useraddr` state?

## Why cross-process instead of same-process threads

Same-process `mmap` and `munmap` calls are serialized by the process
`mmap_lock`, so a thread race cannot reach the driver window. The
CVE-2021-1905 state is shared inside the driver entry, so the race is between
the child's VMA close and the parent's `mmap` across separate processes.

## Bounded operations

1. Disposable static probe run once as the ADB `shell` domain.
2. For each of up to 128 iterations: one 4096-byte `GPUMEM_ALLOC_ID`, one
   `mmap`, one `fork`, the child `munmap`s its inherited mapping and exits, and
   the parent immediately attempts one second `mmap` of the same allocation.
3. Stop the loop immediately if the second `mmap` succeeds (anomaly observed)
   or any stop condition triggers.
4. Cleanup: `munmap`, `GPUMEM_FREE_ID`, `close`, remove the probe.

## Risk, limits, and stop conditions

- Risk: high relative to GOAL 024 — the loop races the driver close/map state
  and could corrupt the KGSL entry reference accounting.
- Limits: at most 128 allocations and 256 `mmap` attempts total, one child per
  iteration, no malformed input, no unbounded loop.
- Stop immediately on: oops/panic, reboot, hang, ADB disconnect, ANR, or any
  anomaly; no parameter widening and no retry after a stop.

## Cleanup

Kill only the disposable process, remove the probe binary, verify process
absence, and confirm SELinux `Enforcing`, `/dev/kgsl-3d0` presence, and boot
state.

## Result — 2026-12-15

The probe ran once as the ADB `shell` domain on the physical BBB100-1 / ABG366
target. Across 128 iterations the child `munmap`ped its inherited mapping while
the parent immediately attempted a second mapping of the same allocation; every
second `mmap` returned `errno=16 (EBUSY)`, `wins=0`, and the process completed
cleanly. Post-test health remained normal: SELinux `Enforcing`,
`/dev/kgsl-3d0` present, boot complete, and the probe binary was removed.

Interpretation: the bounded cross-process trigger did not defeat the shared
`useraddr` busy gate. CVE-2021-1905 remains unresolved; the result is
consistent with the parent re-map consistently observing the still-set mapping
state, and it neither establishes nor rules out a different race window. No
corruption, privilege change, crash, hang, or root result was observed.
