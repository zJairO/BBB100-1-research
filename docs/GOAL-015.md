# GOAL 015 — CVE-2021-1905 exact patch audit

**Status:** COMPLETE — the two published CVE-2021-1905 security-relevant fix themes are not observed in the exact ABG366 function sequence; runtime impact remains unresolved.

1. **Technical question:** Which security-relevant CVE-2021-1905 fixes are present, absent, partial, or unverifiable in ABG366?
2. **Existing evidence:** Exact `kgsl_gpumem_vm_close`, `get_mmap_entry`, `kgsl_mmap`, and related shared-state sequences; public advisory/fix references; ABY299 comparison source.
3. **Missing evidence:** Function-level confirmation for VMA accounting, descriptor locking, and shared-state handling against the authoritative patch.
4. **Scope and permitted operations:** Offline ELF/source comparison only; no race, payload, or device operation.
5. **Dependencies:** GOAL 014 artifact and tool verification.
6. **Concrete tasks:** Retrieve patch references, map each change to functions/fields, compare ABG366 and ABY299, and record runtime uncertainty.
7. **Completion criteria:** Every relevant fix is classified `present`, `absent`, `partial`, or `unverifiable` with exact evidence.
8. **Expected deliverable:** Function-level patch-state matrix.
9. **Terminal conditions:** `COMPLETE` with a supported matrix; `BLOCKED` for unavailable authoritative patch/binary evidence; `UNRESOLVED` where static evidence cannot decide.
## Patch-state matrix

Authoritative public analysis identifies patch CLs `d236d315145f8250523ce9e14897d62e5d6639fc` and `ec3c8cf016991818ca286c4fd92255393c211405`, and explains that both are relevant: one changes `kgsl_gpumem_vm_close()` accounting for shared VMAs, while the other adds locking around memory-descriptor state. See the [Project Zero RCA](https://googleprojectzero.github.io/0days-in-the-wild/0day-RCAs/2021/CVE-2021-1905.html).

| Security-relevant change | Exact ABG366 evidence | State |
| --- | --- | --- |
| Shared-VMA accounting in `kgsl_gpumem_vm_close` | The recovered function at `0xffffffc000511914` clears `entry->memdesc.useraddr` and performs one atomic entry put; no shared-VMA counter/accounting sequence is present in the recovered function. The related ABY299 source has the same pre-fix shape. | **Pre-fix pattern observed; fix not observed.** |
| Locking of shared `memdesc` state | Exact `get_mmap_entry` reads the shared `useraddr` gate; `kgsl_mmap` writes it; the recovered close path clears it before dropping the reference. No lock operation is present in the recovered short close function, and the related source exposes the same unprotected state sequence. | **Pre-fix pattern observed; fix not observed.** |
| VMA route connection | Exact symbols and disassembly connect `get_mmap_entry` → `kgsl_mmap` → `kgsl_gpumem_vm_ops`, including open/close/fault callbacks. | **Confirmed route, not runtime impact.** |

## Assessment

The exact binary strongly supports that the two CVE-2021-1905 fix themes are absent from the compared function-level sequence. This is a patch-state conclusion, not proof that the target can trigger a use-after-free: GOAL 009 never reached a device VMA, GOAL 011 is still unauthorized, and no race, VMA splitting, memory corruption, arbitrary access, or privilege escalation was attempted. The missing converter in GOAL 014 affects independent reconstruction only; it does not change this assessment of the already recovered ELF.
