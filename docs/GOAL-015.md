# GOAL 015 — CVE-2021-1905 exact patch audit

**Status:** PLANNED

1. **Technical question:** Which security-relevant CVE-2021-1905 fixes are present, absent, partial, or unverifiable in ABG366?
2. **Existing evidence:** Exact `kgsl_gpumem_vm_close`, `get_mmap_entry`, `kgsl_mmap`, and related shared-state sequences; public advisory/fix references; ABY299 comparison source.
3. **Missing evidence:** Function-level confirmation for VMA accounting, descriptor locking, and shared-state handling against the authoritative patch.
4. **Scope and permitted operations:** Offline ELF/source comparison only; no race, payload, or device operation.
5. **Dependencies:** GOAL 014 artifact and tool verification.
6. **Concrete tasks:** Retrieve patch references, map each change to functions/fields, compare ABG366 and ABY299, and record runtime uncertainty.
7. **Completion criteria:** Every relevant fix is classified `present`, `absent`, `partial`, or `unverifiable` with exact evidence.
8. **Expected deliverable:** Function-level patch-state matrix.
9. **Terminal conditions:** `COMPLETE` with a supported matrix; `BLOCKED` for unavailable authoritative patch/binary evidence; `UNRESOLVED` where static evidence cannot decide.
10. **Next decision:** Feed only supported classifications into GOAL 017/018; never turn pre-fix code into an exploit claim.
