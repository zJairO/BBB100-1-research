# KGSL and temporary-root research status

This document is a research-status note, not an exploit analysis. No exploit implementation is included or executed.

## Evidence currently established

- The target profile is BBB100-1 / ABG366 / Android 8.1.0 / kernel `3.18.71-perf-ge4f181f` / 2018-09-01 patch level.
- The exact ABG366 boot artifact has been extracted and hashed, and its embedded configuration confirms KGSL and IOMMU support.
- The closest official source is BlackBerry’s MSM8953 `ABY299` branch, not an exact ABG366 source tree.
- Static inspection of ABY299 shows the pre-fix code pattern discussed in [Project Zero’s CVE-2021-1905 analysis](https://googleprojectzero.github.io/0days-in-the-wild/0day-RCAs/2021/CVE-2021-1905.html).
- KALLSYMS-aware reconstruction of the exact ABG366 kernel recovered the relevant functions. The image contains the pre-fix `kgsl_gpumem_vm_close` shared-state sequence, the connected `mmap`/VMA lifecycle, and the pre-fix SVM endpoint-check pattern. The exact generic ioctl route and IOMMU backend are also connected in the recovered ELF.

## Assessment

CVE-2021-1905’s relevant pre-fix code pattern is confirmed in the exact ABG366 image, and the affected mapping lifecycle is statically connected. Exploitability and temporary-root impact remain unresolved because ordinary-app reachability, runtime scheduling, memory lifetime, and privilege impact were not tested. The exact target accepted one valid page-sized map from the ADB `shell` domain; the explicit free result is explained by the exact range gate in F-026. Kernel version, security-patch date, configuration, and a related source tree are not sufficient on their own. BBB100-2/BBB100-3 reports remain separate, build-specific leads.

## Next evidence required

Find an exact ABG366 kernel source archive or patch-bearing source snapshot, or obtain the authorized ordinary-application reachability evidence defined in GOAL 003. Physical-device exploitation, races, fuzzing, and exploit execution remain outside the current authorization.

## GOAL 003 handoff

The offline VA/SVM phase is complete. The exact image reconstructs the normal 64-bit per-process intervals as `[0x500000000, 0x600000000)`, the SVM interval `[0x700000000, 0x800000000)`, and the 32-bit-compatible interval `[0x300000, 0xbf000000)`. The successful shell-domain map returned the CPU user address `0x4cfe621000`, outside those intervals. The exact `kgsl_iommu_set_svm_region` checks accept this high address because they do not enforce the stored upper SVM bound; `kgsl_sharedmem_find` later rejects it through `kgsl_mmu_gpuaddr_in_range`, explaining `SHAREDMEM_FREE` `EINVAL`. The configured range values are static reconstruction; no runtime pagetable dump was taken.

## GOAL 004 mapping/VMA assessment

The exact `get_mmap_entry` path first tries a memory ID and then an address lookup, with the latter gated by `kgsl_mmu_gpuaddr_in_range`. `kgsl_mmap` installs the recovered VMA callbacks only after that lookup, operation validation, shared-`useraddr` busy check, and length checks succeed. The exact `vm_open`/`vm_close` sequence retains the pre-fix shared-state/reference-count pattern associated with CVE-2021-1905. The ordinary-app returned-address `mmap` failed at the range gate, so no VMA callback was exercised. The candidate remains statically plausible but runtime race, memory-corruption, privilege, and root impact remain unresolved.

## GOAL 005 vulnerability and mitigation assessment

The exact image confirms the pre-fix code patterns associated with CVE-2021-1905 and CVE-2020-11261, while the ordinary-app map is reachable and the returned-address device `mmap` is rejected before VMA creation. PAN, hardened usercopy, SELinux, IOMMU, Grsecurity, module-signature enforcement, and disabled user namespaces are meaningful defenses but do not prove either exploitability or impossibility. The 4.14/post-4.12 CVE-2020-11239 analysis and BBB100-2 reports are not directly transferable to ABG366. See `docs/GOAL-005.md` and F-031.
