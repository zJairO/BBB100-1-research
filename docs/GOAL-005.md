# GOAL 005 — Vulnerability and mitigation assessment

**Status:** COMPLETE — target-specific evidence matrix published; no candidate demonstrates temporary root.

## Evidence basis

This assessment uses the exact ABG366 ELF/configuration, the verified runtime observations in F-022/F-024–F-029, the official BlackBerry `msm8953/ABY299` source as a related baseline, and the authoritative public advisories linked below. ABY299 is not treated as an exact ABG366 source substitute.

## Vulnerability and reachability matrix

| Candidate | Public fix/advisory evidence | Exact ABG366 evidence | Reachability and mitigation assessment | Result |
| --- | --- | --- | --- | --- |
| CVE-2021-1905 | The May 2021 [Android Security Bulletin](https://source.android.com/docs/security/bulletin/2021-05-01) and [Project Zero RCA](https://googleprojectzero.github.io/0days-in-the-wild/0day-RCAs/2021/CVE-2021-1905.html) describe a Qualcomm GPU memory-mapping use-after-free and fixes for shared-VMA accounting and locked memory-descriptor state. | Exact `kgsl_gpumem_vm_close`, `get_mmap_entry`, `kgsl_mmap`, and callback paths retain the pre-fix shared `useraddr`/reference sequence (F-014, F-020, F-021, F-030). | An ordinary app can open KGSL and complete one valid map, but its returned CPU VA is rejected by the device-file `mmap` range gate before a VMA is created (F-028, F-029). PAN, hardened usercopy, SELinux, IOMMU, and Grsecurity hardening may constrain impact but do not replace the missing locking/accounting fix. | **Static candidate; runtime lifecycle and exploitability unresolved.** |
| CVE-2020-11261 | The [January 2021 Android Security Bulletin](https://source.android.com/docs/security/bulletin/2021-01-01) lists a Qualcomm Display issue; [GitHub Security Lab’s advisory](https://securitylab.github.com/advisories/GHSL-2020-374-kgsl/) describes an incomplete SVM range check in `kgsl_iommu_set_svm_region`. | Exact `kgsl_iommu_set_svm_region` has the endpoint-check pattern without a separate full-interval/upper-bound check; exact `_alloc_pt` and `kgsl_iommu_addr_in_range` ranges are reconstructed (F-014, F-027). | The valid address/SVM map is accepted from `untrusted_app`, proving interface reachability. The returned CPU VA is then rejected by the generic `mmap`/free lookup gate. No malformed range or security-impact operation was performed. Existing hardening does not establish that the range issue yields corruption or privilege. | **Code pattern and map reachability confirmed; security impact unresolved.** |
| CVE-2020-11239 | [GitHub Security Lab’s advisory](https://securitylab.github.com/advisories/GHSL-2020-375-kgsl/) analyzes a KGSL use-after-free in a `coral-4.14`/post-4.12 ION ABI context. | ABG366 is a 3.18.71 kernel; the exact image contains ION/DMA-BUF-related handlers, but no exact source equivalence or target-specific vulnerable sequence has been established. | The published 4.14 behavior is not directly transferable to the target’s older ION-era code. No exploit material or active test was used. | **Not established for ABG366; low-priority until exact code evidence appears.** |
| CVE-2018-5838 | The [July 2018 Android Security Bulletin](https://source.android.com/docs/security/bulletin/2018-07-01/) identifies a Qualcomm OpenGL ES elevation-of-privilege issue. | The exact kernel configuration enables Qualcomm graphics/KGSL, but no target-specific binary/source proof of the affected OpenGL ES component or fix state was recovered. | The reported 2018-09-01 patch level is later than the bulletin, but patch dates do not prove vendor implementation. No OpenGL ES or privilege test was performed. | **Advisory lead only; target applicability unresolved.** |
| BBB100-2 reports / GhostLock | Third-party reports target BBB100-2 builds ABS154 or ABT975; public claims are not exact-target evidence. | ABG366/BBB100-1 differs in build and kernel suffix. | No code compatibility or patch equivalence was established, and no third-party payload was copied or run. | **Excluded from target conclusion.** |

## Mitigation matrix

| Exact ABG366 setting/observation | What it supports | What it does not establish |
| --- | --- | --- |
| `CONFIG_MSM_KGSL=y`, `CONFIG_MSM_KGSL_IOMMU=y` | The relevant driver and paged IOMMU backend are compiled in. | A vulnerability is exploitable or produces root. |
| SELinux enforcing; `gpu_device` policy allows basic operations for app/shell domains | The node can be policy-reachable; runtime app reachability is independently confirmed by F-028. | SELinux prevents a kernel bug after a reachable ioctl or VMA path. |
| `CONFIG_ARM64_PAN=y`, `CONFIG_ARM64_SW_TTBR0_PAN=y` | User/kernel address separation hardening is present. | It fixes a KGSL lifetime/range bug or rules out all kernel memory corruption. |
| `CONFIG_HARDENED_USERCOPY=y` | Some usercopy boundary mistakes may be caught. | It catches arbitrary driver state races or all out-of-bounds effects. |
| `CONFIG_GRKERNSEC=y`, `CONFIG_GRKERNSEC_PERF_HARDEN=y` | Additional kernel hardening/performance-counter restrictions are compiled in. | It establishes the target’s complete exploit mitigations or blocks a KGSL primitive. |
| `CONFIG_MODULE_SIG_FORCE=y` | Unsigned kernel modules cannot be loaded through the normal module path. | It affects an in-kernel vulnerability’s ability to escalate. |
| `# CONFIG_USER_NS is not set` | User namespaces are not an available generic containment/privilege route. | It proves or disproves KGSL exploitability. |
| `CONFIG_COMPAT=y` | 32-bit compatibility ioctl paths are compiled in. | The compat path has the same validation or is exploitable. |

## Conclusion

The strongest target-specific result is a reachable ordinary-app map combined with exact pre-fix KGSL code patterns and a range-gate rejection before VMA creation. The configuration contains meaningful hardening, but none of the reviewed mitigations proves that the relevant code is patched or that a privilege primitive cannot exist. Conversely, the static pre-fix patterns and older patch level do not prove a reproducible race, memory corruption, or root path.

GOAL 005 therefore classifies CVE-2021-1905 and CVE-2020-11261 as **target-specific static candidates with unresolved security impact**, CVE-2020-11239 as **not directly transferable**, and CVE-2018-5838/BBB100-2 claims as **insufficiently target-specific**. No new active device operation is required for this deliverable.

## Next dependent work

GOAL 006 will review alternative routes and exclude or prioritize them by exact-target evidence quality. Any active validation remains outside this goal sequence unless separately authorized.
