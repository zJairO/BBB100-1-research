# GOAL 003 — KGSL application reachability and VA/SVM analysis

**Status:** ACTIVE — Phase 1 complete; Phase 2 is the next authorized action.

## Scope

Determine whether a normal unprivileged Android application can open `/dev/kgsl-3d0` and complete the previously validated one-page `MAP_USER_MEM` request on the exact BBB100-1 / ABG366 target. This is a reachability investigation, not authorization to obtain root or develop an exploit.

GOAL 001 is recorded as a completed evidence-based assessment with an **UNRESOLVED** temporary-root conclusion. No formal GOAL 002 record or completion evidence was found in the repository; none is inferred.

## Phase 1 — exact offline VA/SVM reconstruction

Authoritative artifact: recovered ABG366 ELF `/tmp/abg366-recovered-vmlinux.sABpG9`, reconstructed from the verified boot image. The binary contains:

- `kgsl_sharedmem_find` at `0xffffffc00050f9cc`;
- `kgsl_ioctl_sharedmem_free` at `0xffffffc000513f48`;
- `kgsl_iommu_addr_in_range` at `0xffffffc000528e1c`;
- `_alloc_pt` at `0xffffffc000529c1c`;
- `kgsl_iommu_set_svm_region` at `0xffffffc00052a084`.

For the normal 64-bit per-process IOMMU pagetable path, `_alloc_pt` stores these half-open intervals in the private pagetable structure:

| Interval | Reconstructed bounds | Purpose |
| --- | --- | --- |
| VA | `[0x500000000, 0x600000000)` | Normal 64-bit GPU VA range |
| SVM | `[0x700000000, 0x800000000)` | 64-bit shared CPU/GPU VA range |
| Compatible VA | `[0x300000, 0xbf000000)` | 32-bit-compatible range |

`kgsl_iommu_addr_in_range` accepts an address if it belongs to any of those three intervals. `kgsl_sharedmem_find` invokes this predicate before scanning the process entry table. `kgsl_ioctl_sharedmem_free` returns `-EINVAL` when that lookup returns `NULL`.

The successful shell-domain map returned `gpuaddr=0x4cfe621000`, which is a CPU user virtual address and lies outside all three reconstructed intervals. The exact `kgsl_iommu_set_svm_region` disassembly performs lower-bound-style endpoint checks but does not enforce the stored upper SVM bound. This explains why the map can succeed while the later explicit free returns `EINVAL`: the map path accepts/registers the address, while the generic lookup path rejects it as out of range.

This is an exact binary explanation of the observed result, not proof of memory corruption, exploitability, or root. The interval values are reconstructed from static initialization; their runtime pagetable instance was not dumped.

## Phase 2 — ordinary application test

The owner authorizes one disposable, minimal application-context test:

1. Build and install without root permissions, privileged signatures, system-app status, SELinux changes, or `run-as`.
2. Confirm the actual process UID and SELinux domain.
3. Attempt one open of `/dev/kgsl-3d0`.
4. If open succeeds, issue only the previously validated one-page, well-formed `MAP_USER_MEM` request.
5. Record sanitized status and release ordinary userspace resources; do not issue `SHAREDMEM_FREE`.
6. Remove the application and verify the device remains healthy.

No retries, loops, malformed requests, mmap/VMA lifecycle tests, races, fuzzing, exploit code, privilege payloads, or root attempts are in scope. If ordinary access fails, record it and stop.

## Phase 3 — assessment gate

Classify the result as application-reachable, application-inaccessible under observed conditions, or inconclusive. If reachable, prepare a separate proposal for any future lifecycle/range validation; do not execute it under GOAL 003.

## Completion criteria

- Phase 1 range reconstruction and `EINVAL` explanation documented;
- actual app UID and SELinux domain recorded;
- app-domain open result recorded;
- one-page mapping result recorded if open succeeds;
- cleanup/device condition recorded;
- clear reachability conclusion and next authorization gate published.
