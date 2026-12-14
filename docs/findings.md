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

## F-005 — Official BlackBerry kernel source discovery (closest public source)

- **Source:** Official [BlackBerry Android kernel repository](https://github.com/blackberry/android-linux-kernel), branch [`msm8953/ABY299`](https://github.com/blackberry/android-linux-kernel/tree/msm8953/ABY299), commit [`a3ca3a86bcbb541083c47743cd26dd2be15f23e8`](https://github.com/blackberry/android-linux-kernel/commit/a3ca3a86bcbb541083c47743cd26dd2be15f23e8). The repository README documents branch names as platform/build identifiers.
- **Direct observations:** The tree declares kernel `3.18.71` in `Makefile`; includes Qualcomm KGSL under `drivers/gpu/msm/`; contains a generated `bbryqc8953_defconfig`; and includes BlackBerry BBB100 device-tree files. The BBB100-1 board ID is explicitly present in [`msm8953-bbry-bbb100-v1.dts`](https://github.com/blackberry/android-linux-kernel/blob/a3ca3a86bcbb541083c47743cd26dd2be15f23e8/arch/arm64/boot/dts/qcom/msm8953-bbry-bbb100-v1.dts).
- **Match assessment:** **Closest public vendor source, not an exact ABG366 match.** It matches vendor origin, MSM8953, BBB100 family, kernel base version, and relevant driver/configuration. The branch/build label is ABY299, and the source snapshot does not prove the target’s `3.18.71-perf-ge4f181f` revision, 2018-08-30 build, or ABG366 patch delta. No `ABG366` branch was returned by the authenticated `git ls-remote` listing of the official repository.
- **Related-source limitation:** It is valid for identifying the relevant code paths and a vendor-family baseline. It is not valid for asserting that ABG366 contains the same code or is exploitable. The minimum additional evidence is an ABG366 source archive/commit, or a reproducible comparison of the ABG366 kernel binary/module hashes and configuration against this tree plus the vendor patch delta.

## F-006 — KGSL static assessment against CVE-2021-1905

- **Advisory evidence:** [Android Security Bulletin—May 2021](https://source.android.com/docs/security/bulletin/2021-05-01) identifies CVE-2021-1905 as a high-severity Qualcomm Display issue. [Google Project Zero’s analysis](https://googleprojectzero.github.io/0days-in-the-wild/0day-RCAs/2021/CVE-2021-1905.html) describes a Qualcomm Adreno GPU memory-mapping use-after-free, states that versions before the 2021-05-01 patch level are affected, and identifies two relevant patch changes: correct accounting in `kgsl_gpumem_vm_close` and locking of `struct kgsl_mem_entry` memory-descriptor state.
- **Source observation in ABY299:** In `drivers/gpu/msm/kgsl.c`, `kgsl_gpumem_vm_close()` unconditionally sets `entry->memdesc.useraddr = 0` and then drops the entry reference. `get_mmap_entry()` separately treats `useraddr != 0` as the “already mapped” check. `struct kgsl_mem_entry` contains no lock protecting `memdesc` in the inspected definition. This is materially consistent with the unpatched code pattern described by Project Zero.
- **Assessment:** **Plausible for the ABY299 source; unknown for ABG366.** The finding is a static code comparison, not exploitability proof, not evidence of a root primitive, and not evidence that ABY299 or ABG366 exposes the vulnerable device node to an unprivileged caller. The owner-reported 2018-09-01 patch level predates the public 2021-05-01 fix, but patch dates alone do not prove that the vendor image retained or backported the vulnerable code.
- **Safety boundary:** No exploit, fuzzing, device interaction, or third-party exploit implementation was used.

## F-007 — Public ABG366 firmware archive (not kernel source)

- **Source:** [HalabTech file record](https://support.halabtech.com/index.php?a=downloads&b=file&id=493588), listed under its [BlackBerry KeyOne firmware directory](https://support.halabtech.com/index.php?a=downloads&b=folder&id=129132).
- **Independent mirror:** [AndroidFileHost record for `ABG366.7z`](https://androidfilehost.com/?fid=1322778262904003826), uploaded by `Jcrutchvt10`, reports MD5 `15d995f8f836d7d1f8f8f7c3d37c8ed6`, upload time 2018-09-12 13:02, and size 1.9 GB. This is a separate public record for an ABG366 KeyOne autoloader; it is not vendor source.
- **Direct observations:** The HalabTech record names `bbry_qc8953_autoloader_user-common-ABG366`, categorizes it as BlackBerry KeyOne firmware, gives a recorded date of 2021-07-23, and reports a 1.95 GB file size. Neither public record exposes a kernel source tree, source archive, boot-image listing, or kernel commit.
- **Match assessment:** **Strong ABG366 firmware lead, not an exact kernel-source match.** The independent filename/build match and reproducible MD5 improve confidence that a real ABG366 autoloader is available, but do not establish which product variants are included or prove that its kernel is the owner-reported BBB100-1 image. The HalabTech unauthenticated direct download request returned HTTP 403/Cloudflare challenge, and no archive contents were inspected.
- **Transfer limits:** The archive may contain a boot image from which a kernel release string/configuration could be independently checked if obtained through an authorized, stable source. Until that happens, it cannot establish ABG366 KGSL patch state or source equivalence.
- **Safety boundary:** No firmware was flashed or connected to a device; no archive contents were downloaded.

## Evidence rules
