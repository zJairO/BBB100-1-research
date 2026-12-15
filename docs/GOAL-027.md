# GOAL 027 — CVE-2021-1905 condition 1: split mapping and shared useraddr

**Status:** COMPLETE — condition 1 reproduced: split plus one VMA close cleared the shared `useraddr` and the full re-map succeeded.

## Research question

Does the ABG366 KGSL driver reproduce CVE-2021-1905 condition 1: after one
larger mapping is split into multiple VMAs and one VMA is closed, does
`kgsl_gpumem_vm_close` clear the shared `entry->memdesc.useraddr` so that the
same allocation can be mapped again while another VMA still references it?

## Basis

The Project Zero RCA states condition 1 is created by splitting a larger
mapping into multiple VMAs and closing one of them; the shared
`memdesc.useraddr` field then no longer blocks a second mapping via
`get_mmap_entry`.

## Bounded operations

1. Disposable static probe run once as the ADB `shell` domain.
2. Open `/dev/kgsl-3d0` with `O_RDWR | O_CLOEXEC`.
3. One `GPUMEM_ALLOC_ID` of three pages (12288 bytes).
4. One `mmap` of the full allocation; `munmap` the middle page to split the
   VMA; `munmap` the left page to close one VMA while the right VMA remains.
5. One follow-up `mmap` of the same allocation and record the result.
6. Ordinary cleanup: `munmap` remaining mappings, `GPUMEM_FREE_ID`, `close`.

## Risk, limits, and stop conditions

- Risk: medium — closes a VMA while a sibling VMA still references the entry.
- Limits: one allocation, one split, one close, one follow-up map, no loops and
  no concurrency.
- Stop immediately on: oops/panic, reboot, hang, ADB disconnect, ANR, or any
  anomaly.

## Cleanup

`munmap` the remaining mappings, free the allocation, `close`, remove the
probe, and verify health.

## Result — 2026-12-15

The first run returned `mmap2_errno=34 (ERANGE)` because the follow-up mapping
requested one page against a three-page entry (a probe length error, not a
driver gate). The corrected run produced: `open_rc=3`,
`alloc_rc=0 id=1 gpuaddr=0x300000 mmapsize=12288`, `mmap1=0`, middle-page
`munmap`, left-VMA `munmap`, `mmap2=0` (second full mapping accepted), and
`free_rc=0`. Post-test health remained normal and the probe was removed.

Interpretation: condition 1 is reproduced. After the VMA was split and one VMA
closed, `kgsl_gpumem_vm_close` cleared the shared `memdesc.useraddr`, and
`get_mmap_entry` returned the entry for a second mapping while the sibling VMA
still referenced it. This is the documented CVE-2021-1905 state error, not yet
the two-process race (condition 2) and not a privilege primitive.
