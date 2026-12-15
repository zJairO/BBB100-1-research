# GOAL 028 — CVE-2021-1905 condition 2: two-process get_unmapped_area race

**Status:** COMPLETE — 256 iterations ran; the start barrier biased the race toward the parent, so the child was rejected every time and no double-success occurred.

## Research question

After condition 1 leaves the shared `memdesc.useraddr` cleared, can a forked
child and the parent (sharing the KGSL fd and GPU address space) both map the
same entry concurrently through `kgsl_get_unmapped_area`, with no lock on the
shared entry?

## Bounded operations

1. Disposable static probe run once as the ADB `shell` domain.
2. Up to 256 iterations: allocate three pages, map, split, close one VMA
   (condition 1), `fork`, and have the parent and child `mmap` the full
   allocation concurrently.
3. Stop immediately if both mappings succeed (race won) or any stop condition
   triggers.
4. Cleanup: `munmap`, `GPUMEM_FREE_ID`, `close`, remove the probe.

## Risk, limits, and stop conditions

- Risk: HIGH — racing the shared entry can corrupt KGSL reference accounting
  and crash or reboot the device.
- Limits: 256 bounded iterations, one fork and one pair of mappings per
  iteration, no malformed input and no unbounded loop.
- Stop immediately on: oops/panic, reboot, hang, ADB disconnect, ANR, or any
  anomaly; no parameter widening after a stop.

## Cleanup

Remove the probe binary and verify SELinux `Enforcing`, `/dev/kgsl-3d0`
presence, and boot state.

## Result — 2026-12-15

Across 256 iterations the parent `mmap` succeeded every time and the child
`mmap` failed every time (`parent=1(0) child=0`); no iteration produced a
double-success and no crash occurred. Post-test health remained normal and the
probe was removed.

Interpretation: the go-pipe barrier gave the parent a head start (the parent
writes the go byte and then maps, while the child maps only after reading it),
so the parent re-established `useraddr` before the child's lookup and the child
was rejected. The child's errno was not captured. The two-process race window
was therefore not fairly exercised and condition 2 remains unresolved.
