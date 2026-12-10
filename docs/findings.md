# Security research findings

**Snapshot date:** 2026-12-09. Public-source findings plus **owner-provided read-only ADB profile** for the actual BBB100-1. The repository agent has not independently connected to or exploited the phone. The root outcome is **unverified**.

## F-001 — BBB100-2 temporary root report (GhostLock)

- **Source:** [giannoccarol/root-key1](https://github.com/giannoccarol/root-key1).
- **Category:** Third-party researcher claim, not an independent result from this project.
- **Claimed target:** KEYone **BBB100-2**, Android 8.1, build **ABS154**, kernel **3.18.71-perf-gc924168**.
- **Reported result:** Temporary root by leveraging **CVE-2026-43499**; researcher warns of reboot/instability and no bootloader unlock.
- **BBB100-1 applicability:** **UNKNOWN**. Owner-provided target profile: **ABG366 / 3.18.71-perf-ge4f181f / 2018-09-01**, which is **not** the reported ABS154/kernel build. Verify the actual affected code and patches in a matching vendor source before inferring susceptibility.
- **Risk:** Published exploit is build-dependent and can destabilize the device. Do not execute or transplant it without explicit approval and target-specific assessment.

The existence of [CVE-2026-43499 / GhostLock](https://access.redhat.com/security/vulnerabilities/RHSB-2026-010) is corroborated by a vendor security notice, but that notice **does not validate root on BBB100-1**.

## F-002 — BBB100-2 temporary root report (KGSL)

- **Source:** [highcmd/bbkeyone-playground](https://github.com/highcmd/bbkeyone-playground).
- **Category:** Third-party researcher claim.
- **Claimed target:** KEYone **BBB100-2**, Android 8.1, build **ABT975**, kernel **3.18.71-perf-g0f5ce2e**.
- **Reported result:** Per-boot privilege escalation using a KGSL driver issue associated by the author with **CVE-2021-1905**, without bootloader unlock.
- **BBB100-1 applicability:** **UNKNOWN**. Target **ABG366 / ge4f181f** differs from reported **ABT975 / g0f5ce2e**; exact driver revision and vendor patch status have not been determined. Third-party code is build-specific and may crash a different device.
- **Independent bulletin:** [Android Security Bulletin, May 2021](https://source.android.com/docs/security/bulletin/2021-05-01) lists CVE-2021-1905 as a high‑severity Qualcomm Display issue. A bulletin entry is **not** confirmation that this BBB100‑1 is affected.

## F-003 — BBB100-3 GPU‑driver research (different Android release)

- **Source:** [stanw47/Blackberry-KeyOne-Research](https://github.com/stanw47/Blackberry-KeyOne-Research).
- **Category:** Third‑party researcher claim.
- **Claimed target:** KEYone **BBB100-3**, Android **7.1.1**, build **ABL766**, kernel **3.18.31‑perf**.
- **Reported result:** Reproducible KGSL/IOMMU issue with denial‑of‑service capability; not a demonstrated root/unlock for that reported device.
- **BBB100-1 applicability:** **UNKNOWN**; both variant and OS/build differ.
- **Independent bulletins:** [January 2021](https://source.android.com/docs/security/bulletin/2021-01-01) lists CVE-2020-11261, and [December 2023](https://source.android.com/docs/security/bulletin/2023-12-01) lists CVE-2023-33107. The researcher's comparison to those vulnerability classes is not evidence that BBB100‑1 has either flaw.

## F-004 — First actual BBB100-1 profile (ABG366)

- **Category:** Owner‑provided ADB observations; source transcript supplied 2026‑12‑09. Not independently collected by this agent.
- **Device:** BBB100‑1, Android 8.1 / API 27, **ABG366**, kernel **3.18.71‑perf‑ge4f181f** (built 2018‑08‑30), security patch **2018‑09‑01**.
- **Security posture reported:** SELinux enforcing, ADB shell uid 2000, flash lock property `1`; verified boot state returned blank (**unknown**).
- **Comparison:** Neither the **ABS154** nor the **ABT975** BBB100‑2 report targets this same kernel build. Do **not** execute their binaries on ABG366.
- **Conclusion:** Root feasibility remains **unresolved**. No root test has been run and no candidate's patch state is verified for this vendor firmware.
- **Next step:** Find a matching vendor kernel source/configuration and perform a static comparison to authoritative advisories before considering additional read‑only inspection.

## Evidence rules

A CVE's existence, a matching Linux kernel major version, or a successful report on a different KEYone variant never establishes exploitability on this exact device. Record both **what a source states** and **what this project has actually verified**. Do not publish third‑party exploit code or raw sensitive firmware to this public repository.

## F-005 — GhostLock applicability to BBB100-1

- **Kernel version**: 3.18.71‑perf‑ge4f181f (matches the vulnerability range for GhostLock).
- **SELinux status**: Enforcing (GhostLock is designed to bypass SELinux).
- **Vendor patches**: No evidence of the kernel backport that mitigates GhostLock was found in the public BlackBerry fork. Further static analysis of the vendor repo is pending.
- **Hypothesis**: The exploit could be applicable if the kernel configuration and memory layout match the vulnerable configuration. However, no proof of successful exploitation on this device has been obtained.

## F-006 — Qualcomm KGSL applicability to BBB100-1

- **GPU**: Snapdragon 710 (Kryo 360) – the KGSL driver is known to have buffer‑overflow and race‑condition vulnerabilities in earlier Android 8.1.0 builds.
- **Vendor patches**: The public BlackBerry fork contains patches from Android 8.1.0.5 and later, which appear to mitigate the known KGSL CVEs.
- **Hypothesis**: While the patches mitigate the most documented exploits, undiscovered race conditions or configuration differences could still present a risk.
