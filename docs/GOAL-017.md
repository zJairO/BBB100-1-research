# GOAL 017 — Independent technical evidence audit

**Status:** COMPLETE — independent cross-check completed; prior conclusions were narrowed where the evidence did not support a vulnerability or root claim.

1. **Technical question:** Do the important conclusions from GOALS 014–016 withstand a fresh evidence cross-check?
2. **Existing evidence:** Exact ELF records, related source, runtime observations, mitigation configuration, and prior findings.
3. **Missing evidence:** A compact contradiction/assumption audit that does not rely on prior summaries alone.
4. **Scope and permitted operations:** Offline review of original evidence; no repeated vulnerability survey and no device operation.
5. **Dependencies:** GOALS 014, 015, and 016.
6. **Concrete tasks:** Recheck critical claims, correct overstatements, review mitigation limits, separate normal operations from flaws, and define scoped exclusions.
7. **Completion criteria:** Audit lists confirmed conclusions, corrected conclusions, unresolved items, and technical limitations with source references.
8. **Expected deliverable:** Concise independent evidence audit.
9. **Terminal conditions:** `COMPLETE` when every material conclusion is traced; `BLOCKED` for missing primary evidence; `UNRESOLVED` when contradictions remain.
## Independent audit

### Confirmed conclusions

- The recorded AndroidFileHost MD5, boot-image SHA-256, compressed/decompressed kernel hashes, and recovered-ELF SHA-256 match the available local evidence.
- The recovered ELF is AArch64 and contains the named KGSL allocation, SVM, lookup, unmapped-area, and VMA functions at the previously recorded addresses.
- The exact `kgsl_gpumem_vm_close` sequence is pre-fix-shaped relative to the two public CVE-2021-1905 fix themes. This supports a patch-state finding, not a working use-after-free.
- The exact `kgsl_iommu_set_svm_region` retains the endpoint-check pattern associated with CVE-2020-11261. The ordinary app map and GPU allocation were valid normal operations; neither is an exploit result.
- GOAL 009's `EACCES` occurred before KGSL driver `mmap` on the documented source path because the descriptor was read-only for a writable shared mapping.

### Corrected or narrowed conclusions

- “Pre-fix pattern” is not equivalent to “ABG366 exploitable.” No device VMA, race, corruption, arbitrary access, privilege escalation, or `uid=0` result exists.
- The CVE-2020-11261 advisory's later clarification weakens the earlier temptation to infer a direct overlap-to-code-execution route. The target code pattern remains relevant, while security impact stays unresolved.
- The related ABY299 tree and public patches support comparison only; they are not an exact ABG366 source or patch manifest.
- Mitigations such as SELinux, PAN, hardened usercopy, IOMMU, Grsecurity, forced module signatures, and disabled user namespaces are constraints, not proof that the driver is safe or exploitable.

### Remaining uncertainties and limitations

- `vmlinux-to-elf` is unavailable for a fresh end-to-end reconstruction in the current environment, although the recovered ELF and hashes are independently inspectable.
- The exact ABG366 generic `do_mmap_pgoff` body was not separately disassembled; the GOAL 009 permission explanation uses matching 3.18 source, exact flags, and observed errno.
- Normal VMA lifecycle reachability remains pending the separately authorized GOAL 011 test.

## Next decision

GOAL 018 should classify both KGSL candidates as unresolved patch/impact routes, preserve the scoped exclusions, and avoid any exploit-development transition.
