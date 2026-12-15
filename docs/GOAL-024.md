# GOAL 024 — CVE-2021-1905 shared-VMA accounting observation

**Status:** COMPLETE — bounded fork probe executed; the post-exit second mapping returned `-EBUSY`, so the pre-fix shared-VMA anomaly did not manifest under this sequential trigger shape.

## Research question

Does the exact ABG366 KGSL driver expose an observable pre-fix shared-VMA
accounting anomaly: after one valid ID-based mapping is inherited across
`fork()`, does closing the inherited VMA on one side clear the shared
`useraddr` state so that the other side can re-map the same allocation instead
of receiving `-EBUSY`?

## Hypothesis

The recovered `kgsl_gpumem_vm_close` clears `entry->memdesc.useraddr` and drops
one reference without shared-VMA accounting, and `get_mmap_entry` rejects a
nonzero `useraddr` with `-EBUSY`. After a fork-inherited VMA is closed in the
child, the shared `useraddr` is cleared while the parent VMA still references
the entry, so a second mapping of the same allocation from the parent should
pass the `-EBUSY` gate. The fixed behavior rejects that second mapping.

## Affected device and build

BBB100-1 / ABG366, Android 8.1.0 (API 27), kernel `3.18.71-perf-ge4f181f`,
security patch 2018-09-01, SELinux `Enforcing`. Emulators are excluded; every
command targets the physical device serial only.

## Bounded operations

1. Disposable native probe run once as the ADB `shell` domain from
   `/data/local/tmp`.
2. Open `/dev/kgsl-3d0` with `O_RDWR | O_CLOEXEC`.
3. One `IOCTL_KGSL_GPUMEM_ALLOC_ID` request (4096 bytes, no CPU-map flag).
4. One valid writable shared `mmap` at `id << PAGE_SHIFT` using the returned
   `mmapsize`.
5. `fork()` once; the child closes its descriptor and `_exit(0)`.
6. The parent waits for the child, then makes exactly one second `mmap` of the
   same allocation and records the result.
7. Ordinary cleanup: `munmap` (up to two mappings), `GPUMEM_FREE_ID`, `close`.

## Risk, limits, and stop conditions

- Risk: medium — the probe exercises the pre-fix VMA close path and may
  destabilize KGSL/GPU.
- Limits: one allocation, one fork, at most three total `mmap` attempts, no
  loops, no malformed input, no concurrency beyond the single fork, target
  runtime under five minutes.
- Stop immediately on: kernel oops/panic, reboot, hang, ADB disconnect, ANR,
  cross-process impact, or any result requiring a changed parameter or retry.
  No retry and no parameter widening.

## Cleanup

Terminate only the disposable process, remove the probe binary, verify
process/package absence, and confirm SELinux `Enforcing`, `/dev/kgsl-3d0`
presence, and boot state.

## Result — 2026-12-15

The probe ran once as the ADB `shell` domain on the physical BBB100-1 / ABG366
target: `open_rc=3`, `alloc_rc=0 id=1 gpuaddr=0x300000 mmapsize=4096`,
`mmap1=0`, `fork_rc` child pid and 0, `child_status=0x0`,
`mmap2=-1 mmap2_errno=16 (EBUSY)`, `free_rc=0`. Post-test health remained
normal: SELinux `Enforcing`, `/dev/kgsl-3d0` present, boot complete, and the
probe binary was removed.

Interpretation: after the child closed its descriptor and exited, the parent's
second mapping of the same allocation was rejected with `-EBUSY`. This is
consistent with the shared `useraddr` busy gate still being effective under
this sequential trigger shape; it neither reproduces nor disproves the
CVE-2021-1905 race, which requires a concurrent close/map window rather than a
post-exit second mapping. No crash, hang, reboot, kernel warning, or
cross-process impact was observed.
