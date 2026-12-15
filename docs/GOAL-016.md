# GOAL 016 — CVE-2020-11261 exact patch audit

**Status:** PLANNED

1. **Technical question:** What exact patch state does the ABG366 SVM/IOMMU range logic represent?
2. **Existing evidence:** Recovered `kgsl_iommu_set_svm_region`, reconstructed intervals, successful normal app SVM map, and rejected generic lookup observations.
3. **Missing evidence:** A precise comparison with the documented corrected interval validation and any vendor-specific implementation difference.
4. **Scope and permitted operations:** Offline binary/source/advisory analysis only; no malformed range, bypass, or physical test.
5. **Dependencies:** GOAL 014; may run independently of GOAL 015 after 014.
6. **Concrete tasks:** Review advisory/fix references, map interval checks, reconcile map/lookup behavior, and separate static from runtime facts.
7. **Completion criteria:** The exact target is classified as confirmed missing fix, alternative implementation, or unresolved patch state with evidence gaps listed.
8. **Expected deliverable:** Precise target-specific patch-state assessment.
9. **Terminal conditions:** `COMPLETE` with a supported classification; `BLOCKED` for unavailable patch/binary evidence; `UNRESOLVED` where impact cannot be decided.
10. **Next decision:** Feed the patch-state result into the independent audit without inferring exploitability.
