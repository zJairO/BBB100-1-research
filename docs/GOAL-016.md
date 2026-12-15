# GOAL 016 — CVE-2020-11261 exact patch audit

**Status:** COMPLETE — exact ABG366 retains the published incomplete endpoint-check pattern; security impact and patch equivalence remain unresolved.

1. **Technical question:** What exact patch state does the ABG366 SVM/IOMMU range logic represent?
2. **Existing evidence:** Recovered `kgsl_iommu_set_svm_region`, reconstructed intervals, successful normal app SVM map, and rejected generic lookup observations.
3. **Missing evidence:** A precise comparison with the documented corrected interval validation and any vendor-specific implementation difference.
4. **Scope and permitted operations:** Offline binary/source/advisory analysis only; no malformed range, bypass, or physical test.
5. **Dependencies:** GOAL 014; may run independently of GOAL 015 after 014.
6. **Concrete tasks:** Review advisory/fix references, map interval checks, reconcile map/lookup behavior, and separate static from runtime facts.
7. **Completion criteria:** The exact target is classified as confirmed missing fix, alternative implementation, or unresolved patch state with evidence gaps listed.
8. **Expected deliverable:** Precise target-specific patch-state assessment.
9. **Terminal conditions:** `COMPLETE` with a supported classification; `BLOCKED` for unavailable patch/binary evidence; `UNRESOLVED` where impact cannot be decided.
## Patch-state assessment

The [GHSL advisory](https://securitylab.github.com/advisories/GHSL-2020-374-kgsl/) identifies the relevant path through `IOCTL_KGSL_MAP_USER_MEM` to `kgsl_iommu_set_svm_region`, and describes the missing full-interval/global-overlap validation. It also records a later clarification that the original report's proposed global-region exploitation was incomplete and that CVE-2023-33107 may be the more likely vector. That clarification makes an exploit claim less justified; it does not remove the code-pattern question.

| Property | Exact ABG366 evidence | State |
| --- | --- | --- |
| SVM endpoint checks | Recovered `kgsl_iommu_set_svm_region` at `0xffffffc00052a084` computes/checks the start endpoint and `gpuaddr + size`, then proceeds to page-table work. | **Pre-fix pattern observed.** |
| Full interval/overlap validation | No separate full-interval or integer-wrap/global-overlap validation was identified in the recovered control flow; ABY299 shows the corresponding endpoint pattern. | **Missing fix strongly indicated; exact vendor patch equivalence unresolved.** |
| Normal runtime reachability | One valid SVM map succeeded from an ordinary app, but the returned CPU VA was rejected by the generic lookup/range gate; GOAL 009's normal GPU allocation did not exercise SVM. | **Reachability partial and bounded.** |
| Security impact | No malformed range, overlap, corruption, arbitrary access, or privilege operation was performed. | **Unresolved; not a root finding.** |

## Assessment

The exact image retains the vulnerable-looking validation pattern associated with CVE-2020-11261, but the evidence does not establish that ABG366 is exploitable or that the issue yields temporary root. The successful normal map and later `EINVAL` lookup rejection are compatible with the documented asymmetry, not proof of corruption. No parameter workaround or physical test is justified by this audit.
