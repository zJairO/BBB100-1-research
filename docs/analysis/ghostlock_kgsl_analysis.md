# KGSL and temporary-root research status

This document is a research-status note, not an exploit analysis. No exploit implementation is included or executed.

## Evidence currently established

- The target profile is BBB100-1 / ABG366 / Android 8.1.0 / kernel `3.18.71-perf-ge4f181f` / 2018-09-01 patch level.
- The exact ABG366 boot artifact has been extracted and hashed, and its embedded configuration confirms KGSL and IOMMU support.
- The closest official source is BlackBerry’s MSM8953 `ABY299` branch, not an exact ABG366 source tree.
- Static inspection of ABY299 shows the pre-fix code pattern discussed in [Project Zero’s CVE-2021-1905 analysis](https://googleprojectzero.github.io/0days-in-the-wild/0day-RCAs/2021/CVE-2021-1905.html).
- KALLSYMS-aware reconstruction of the exact ABG366 kernel recovered the relevant functions. The image contains the pre-fix `kgsl_gpumem_vm_close` shared-state sequence, the connected `mmap`/VMA lifecycle, and the pre-fix SVM endpoint-check pattern. The exact generic ioctl route and IOMMU backend are also connected in the recovered ELF.

## Assessment

CVE-2021-1905’s relevant pre-fix code pattern is confirmed in the exact ABG366 image, and the affected mapping lifecycle is statically connected. Exploitability and temporary-root impact remain unresolved because runtime scheduling, memory lifetime, device-node exposure, and privilege impact were not tested. Kernel version, security-patch date, configuration, and a related source tree are not sufficient on their own. BBB100-2/BBB100-3 reports remain separate, build-specific leads.

## Next evidence required

Find an exact ABG366 kernel source archive or patch-bearing source snapshot, or obtain authorized runtime evidence for the device node and a controlled, approved reproduction. Physical-device testing and exploit execution remain outside the current authorization.
