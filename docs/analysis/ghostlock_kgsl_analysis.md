# KGSL and temporary-root research status

This document is a research-status note, not an exploit analysis. No exploit implementation is included or executed.

## Evidence currently established

- The target profile is BBB100-1 / ABG366 / Android 8.1.0 / kernel `3.18.71-perf-ge4f181f` / 2018-09-01 patch level.
- The exact ABG366 boot artifact has been extracted and hashed, and its embedded configuration confirms KGSL and IOMMU support.
- The closest official source is BlackBerry’s MSM8953 `ABY299` branch, not an exact ABG366 source tree.
- Static inspection of ABY299 shows the pre-fix code pattern discussed in [Project Zero’s CVE-2021-1905 analysis](https://googleprojectzero.github.io/0days-in-the-wild/0day-RCAs/2021/CVE-2021-1905.html).
- Offline inspection of the stripped ABG366 kernel did not recover enough symbol or load-address information to determine whether that code or the later fixes are present.

## Assessment

CVE-2021-1905 applicability to ABG366 is plausible but unverified. Kernel version, security-patch date, configuration, and a related source tree are not sufficient to prove a vulnerability or a temporary-root path. BBB100-2/BBB100-3 reports remain separate, build-specific leads.

## Next evidence required

Find an exact ABG366 kernel source archive or patch-bearing source snapshot, or obtain a reproducible function-level binary comparison with a verified symbol map. Physical-device testing and exploit execution remain outside the current authorization.
