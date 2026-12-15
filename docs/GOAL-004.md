# GOAL 004 — KGSL mapping and VMA semantics

**Status:** COMPLETE — exact mapping and VMA semantics reconstructed offline; runtime race behavior remains unresolved and gated.

## Scope and evidence

This goal used only the recovered exact ABG366 ELF `/tmp/abg366-recovered-vmlinux.sABpG9` and the already documented runtime observations. No device interaction, race, malformed request, or exploit operation was performed.

Relevant exact symbols:

| Function | Address |
| --- | --- |
| `kgsl_gpumem_vm_open` | `0xffffffc00050f414` |
| `kgsl_gpumem_vm_fault` | `0xffffffc00050f45c` |
| `kgsl_gpumem_vm_close` | `0xffffffc000511914` |
| `get_mmap_entry` | `0xffffffc0005125d8` |
| `kgsl_get_unmapped_area` | `0xffffffc0005126d8` |
| `kgsl_mmap` | `0xffffffc000512a04` |
| `kgsl_ioctl_map_user_mem` | `0xffffffc000514bc0` |
| `kgsl_iommu_set_svm_region` | `0xffffffc00052a084` |

## Reconstructed address and mapping semantics

The normal 64-bit per-process IOMMU pagetable intervals reconstructed from `_alloc_pt` are:

- ordinary VA: `[0x500000000, 0x600000000)`;
- 64-bit SVM: `[0x700000000, 0x800000000)`;
- 32-bit-compatible: `[0x300000, 0xbf000000)`.

`kgsl_iommu_addr_in_range` accepts an address in any of those half-open intervals. The valid one-page `MAP_USER_MEM` request used the CPU-map flag, and the exact route stores the supplied CPU `hostptr` as the entry's `gpuaddr` after the SVM reservation/map path. The observed returned value `0x4cfe621000` is a CPU user virtual address outside all three generic lookup intervals.

The exact `kgsl_iommu_set_svm_region` endpoint checks do not enforce the stored upper SVM bound. Consequently, the map path can accept/register the high CPU VA while later generic lookup rejects it. This accounts for both observed `SHAREDMEM_FREE` and returned-address device `mmap` `EINVAL` results without requiring a missing entry or a memory-corruption explanation.

## Exact `mmap` lookup and VMA lifecycle

`get_mmap_entry` performs the following sequence:

1. Try `kgsl_sharedmem_find_id(private, pgoff)`.
2. If no ID entry is found, call `kgsl_sharedmem_find(private, pgoff << PAGE_SHIFT)`.
3. The address fallback first invokes `kgsl_mmu_gpuaddr_in_range`; a rejected address returns `NULL`, which becomes `-EINVAL`.
4. For a found entry, require non-null memory operations, `vmflags`, and `vmfault` callbacks.
5. Reject a nonzero shared `entry->memdesc.useraddr` with `-EBUSY`.
6. Validate the requested VMA length against the entry footprint/size; a mismatch returns `-ERANGE`.
7. Return a referenced entry to `kgsl_mmap`.

After that gate, `kgsl_mmap` stores the entry at the VMA private-data field, merges the memory flags, selects cache attributes, installs the exact `kgsl_gpumem_vm_ops` table, and writes the VMA start into the shared `entry->memdesc.useraddr` field. The exact VMA operation table contains `open`, `fault`, and `close` callbacks.

`kgsl_gpumem_vm_open` loads the entry from `vma->vm_private_data` and atomically increments its reference count; if the count is already zero it clears the VMA private-data field. `kgsl_gpumem_vm_close` loads the same field, clears `entry->memdesc.useraddr` first, then atomically decrements the reference count and destroys the entry if the count reaches zero. The exact close ordering and shared state match the pre-fix CVE-2021-1905 race shape.

## Reconciliation with runtime evidence

The ordinary-app range-gate probe repeated one valid map and used its returned `gpuaddr` as the KGSL file `mmap` offset. It returned `EINVAL` before `get_mmap_entry` could return an entry, so no device VMA, `vm_open`, `vm_fault`, or `vm_close` callback was exercised. The test therefore confirms application reachability of the map ioctl and the range rejection, not the VMA lifecycle.

## Assessment

The CVE-2021-1905-related code remains a plausible target-specific research candidate at the static-code level: the exact image contains the connected `mmap` route, shared `useraddr` gate, VMA private entry, atomic reference operations, and close-time shared-state clearing. However, the observed ordinary-app path does not reach that lifecycle with the returned CPU VA. No evidence currently demonstrates multiple VMAs, a scheduling window, use-after-free, memory corruption, arbitrary access, privilege escalation, or temporary root.

The minimum missing evidence is a separately authorized, controlled test of a valid in-range KGSL allocation and its single-VMA lifecycle, followed by any separately approved concurrency or security-impact work. GOAL 004 does not authorize those active tests.

## Completion checkpoint

- Exact ELF mapping, range, lookup, and VMA callback paths documented.
- `EINVAL` results reconciled with the range predicate.
- Static race-shaped state distinguished from runtime exploitability.
- No active device test performed in this goal.
- Next dependent work: GOAL 005 vulnerability and mitigation assessment.
