# Security research findings

**Snapshot date:** 2026-12-09. These findings are from **public source review only**. The project's BBB100-1 has not been connected, analyzed, exploited, or verified.

## F-001 — BBB100-2 temporary root report (GhostLock)

- **Source:** [giannoccarol/root-key1](https://github.com/giannoccarol/root-key1).
- **Category:** Third-party researcher claim, not an independent result from this project.
- **Claimed target:** KEYone **BBB100-2**, Android 8.1, build **ABS154**, kernel **3.18.71-perf-gc924168**.
- **Reported result:** Temporary root by leveraging **CVE-2026-43499**; researcher warns of reboot/instability and no bootloader unlock.
- **BBB100-1 applicability:** **UNKNOWN**; no matching build/kernel profile or device verification.
- **Risk:** Published exploit is build-dependent and can destabilize the device. Do not execute or transplant it without explicit approval and target-specific assessment.

The existence of [CVE-2026-43499 / GhostLock](https://access.redhat.com/security/vulnerabilities/RHSB-2026-010) is corroborated by a vendor security notice, but that notice **does not validate root on BBB100-1**.

## F-002 — BBB100-2 temporary root report (KGSL)

- **Source:** [highcmd/bbkeyone-playground](https://github.com/highcmd/bbkeyone-playground).
- **Category:** Third-party researcher claim.
- **Claimed target:** KEYone **BBB100-2**, Android 8.1, build **ABT975**, kernel **3.18.71-perf-g0f5ce2e**.
- **Reported result:** Per-boot privilege escalation using a KGSL driver issue associated by the author with **CVE-2021-1905**, without bootloader unlock.
- **BBB100-1 applicability:** **UNKNOWN**; the report states it depends on exact kernel/build properties and warns about crashes.
- **Independent bulletin:** [Android Security Bulletin, May 2021](https://source.android.com/docs/security/bulletin/2021-05-01) lists CVE-2021-1905 as a high-severity Qualcomm Display issue. A bulletin entry is **not** confirmation that this BBB100-1 is affected.

## F-003 — BBB100-3 GPU-driver research (different Android release)

- **Source:** [stanw47/Blackberry-KeyOne-Research](https://github.com/stanw47/Blackberry-KeyOne-Research).
- **Category:** Third-party researcher claim.
- **Claimed target:** KEYone **BBB100-3**, Android **7.1.1**, build **ABL766**, kernel **3.18.31-perf**.
- **Reported result:** Reproducible KGSL/IOMMU issue with denial-of-service capability; not a demonstrated root/unlock for that reported device.
- **BBB100-1 applicability:** **UNKNOWN**; both variant and OS/build differ.
- **Independent bulletins:** [January 2021](https://source.android.com/docs/security/bulletin/2021-01-01) lists CVE-2020-11261, and [December 2023](https://source.android.com/docs/security/bulletin/2023-12-01) lists CVE-2023-33107. The researcher's comparison to those vulnerability classes is not evidence that BBB100-1 has either flaw.

## F-004 — No verified result for this BBB100-1

- **Category:** Local evidence status.
- **Observation:** This project has not collected a firmware fingerprint, compared its vendor patches, or performed an authorized proof on the owner's device.
- **Conclusion:** Root feasibility remains **unresolved**, not proved and not ruled out.
- **Next step:** Gather sanitized, read-only device properties described in [device.md](device.md), then revisit F-001 through F-003 against the exact build.

## Evidence rules

A CVE's existence, a matching Linux kernel major version, or a successful report on a different KEYone variant never establishes exploitability on this exact device. Record both **what a source states** and **what this project has actually verified**. Do not publish third-party exploit code or raw sensitive firmware to this public repository.
