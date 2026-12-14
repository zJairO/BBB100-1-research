# Security research findings

**Snapshot date:** 2026-12-14. Public-source findings plus **owner-provided read-only ADB profile** for the actual BBB100-1. The repository agent has not independently connected to or exploited the phone. The root outcome is **unverified**.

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
- **Match assessment:** **Strong ABG366 firmware lead, not an exact kernel-source match.** The independent filename/build match and reproducible MD5 improve confidence that a real ABG366 autoloader is available, but do not establish which product variants are included or prove that its kernel is the owner-reported BBB100-1 image. The HalabTech unauthenticated direct download request returned HTTP 403/Cloudflare challenge; archive contents were inspected later through the AndroidFileHost mirror in F-008.
- **Transfer limits:** The archive does contain a boot image, as documented in F-008. Its extracted identity does not establish ABG366 KGSL patch state or source equivalence.
- **Safety boundary:** No firmware was flashed or connected to a device. The later static download and extraction are documented separately in F-008/F-009.

## F-008 — Exact ABG366 boot image and kernel identity

- **Artifact provenance:** The AndroidFileHost archive from F-007 was downloaded to a temporary analysis directory and its MD5 matched the published value exactly: `15d995f8f836d7d1f8f8f7c3d37c8ed6`.
- **Archive observation:** The archive contains `img/boot.img` (32,507,904 bytes), `img/recovery.img`, and platform images. The extracted `boot.img` is identified as an Android boot image with 2048-byte pages and has SHA-256 `3118aacffdab6cd61c9a59067aa305c525e14cff77a20af986208e3b85d22c6e`.
- **Kernel identity:** Static extraction of the gzip-compressed kernel from that boot image produced an ARM64 Linux image. Its embedded strings report `Linux version 3.18.71-perf-ge4f181f` and `#1 SMP PREEMPT Thu Aug 30 01:21:17 EDT 2018`; the compressed kernel SHA-256 is `909e3e2777fb39882aebbe24cdfa1a03271ee61c9384ce4150d979dcd05dacef`, and the decompressed kernel SHA-256 is `3fc20560a9d46408024597b0cf5657112082100913f53ca5e0084f587b4bba60`.
- **Build/variant evidence:** The boot image command line contains `build_number=ABG366` and `androidboot.build_number=ABG366`. Its kernel strings include `BBB100-1`/`bbb100global` alongside other universal BBB100 profiles. This is strong evidence that the artifact is the target build family and exact reported kernel release/date; it does not prove which variant-specific DTB or runtime selection was used on the owner’s handset.
- **Assessment:** **Exact kernel identity confirmed from a public firmware artifact; exact source and KGSL patch state remain unconfirmed.** This is stronger than filename-only evidence and is sufficient to treat the artifact as representative of the target kernel release for further static/binary analysis. It is not proof of exploitability or root.

## F-009 — Embedded ABG366 kernel configuration

- **Direct observations:** The kernel contains an extractable embedded configuration (`CONFIG_IKCONFIG=y`). Relevant values include `CONFIG_MSM_KGSL=y`, `CONFIG_MSM_KGSL_IOMMU=y`, `CONFIG_COMPAT=y`, `CONFIG_ARM64_SW_TTBR0_PAN=y`, `CONFIG_ARM64_PAN=y`, `CONFIG_HARDENED_USERCOPY=y`, `CONFIG_SECURITY_SELINUX=y`, `CONFIG_MODULE_SIG_FORCE=y`, `CONFIG_GRKERNSEC=y`, `CONFIG_GRKERNSEC_PERF_HARDEN=y`, and `# CONFIG_USER_NS is not set`.
- **Comparison:** These settings substantially align with the official ABY299 BlackBerry `bbryqc8953_defconfig` for KGSL, compatibility, PAN, hardened usercopy, SELinux, module signatures, and Grsecurity hardening. The comparison supports source-family representativeness but does not establish identical driver source or patch completeness; some target settings are generated or selected indirectly and are not a byte-for-byte defconfig match.
- **Security interpretation:** The configuration confirms meaningful kernel hardening and KGSL/IOMMU enablement, but these mitigations do not establish that a memory-management vulnerability is absent or unexploitable. CVE-2021-1905 applicability remains **plausible but unverified** until the exact KGSL implementation or a sufficiently discriminating binary analysis is established.
- **Safety boundary:** Analysis was offline/static. No boot image was flashed, booted, or modified; the large archive and extracted artifacts remain outside the repository.

## F-010 — ABG366 binary-level KGSL comparison limit

- **Reference behavior:** [Project Zero’s CVE-2021-1905 analysis](https://googleprojectzero.github.io/0days-in-the-wild/0day-RCAs/2021/CVE-2021-1905.html) identifies two relevant changes: `kgsl_gpumem_vm_close()` must account for shared VMAs, and KGSL memory-descriptor state needs locking. The public Android kernel history also shows the later locking change adding a lock to `struct kgsl_memdesc` and protecting GPU-address state in the SVM path ([commit diff](https://android.googlesource.com/kernel/msm/+/ec3c8cf016991818ca286c4fd92255393c211405^!/)).
- **ABG366 observations:** The exact decompressed kernel (`3fc20560a9d46408024597b0cf5657112082100913f53ca5e0084f587b4bba60`) contains `kgsl_get_unmapped_area`, `kgsl_mem_entry_destroy`, and `useraddr` trace strings. It does not expose a usable `kgsl_gpumem_vm_close` symbol/string through ordinary `strings` inspection. Host availability was limited to generic `objdump`/`readelf`; the raw decompressed image has no recovered symbol table or verified load address for a function-level disassembly.
- **Assessment:** **No binary patch verdict.** These observations neither prove that ABG366 retains the ABY299 flaw nor prove that the relevant fixes were backported. The exact source/patch delta remains the minimum missing evidence for a definitive static determination; root feasibility therefore remains unresolved.
- **Safety boundary:** Only offline extraction and inspection were performed. No kernel code, exploit, fuzzing, device interaction, or firmware modification was used.

## F-011 — Additional exact-source discovery checks

- **Official repository check:** An authenticated `git ls-remote --heads --tags` against [BlackBerry’s official Android kernel repository](https://github.com/blackberry/android-linux-kernel) returned the MSM8953 branch `msm8953/ABY299` at `a3ca3a86bcbb541083c47743cd26dd2be15f23e8`; no `ABG366` MSM8953 branch was returned. The repository is now archived/read-only, which limits future upstream updates but does not itself prove that no separate archive exists.
- **Rejected candidate:** The previously suggested `blackberry/blackberry-keyone-kernel` repository returned Git “repository not found” and HTTP 404. It is not evidence of an exact source tree.
- **Historical lead:** Official repository issue [#4](https://github.com/blackberry/android-linux-kernel/issues/4), opened 2017-12-08 under “No sources for KEYone/Motion/Aurora,” documents a contemporaneous source-availability concern. It does not prove that no later ABG366 archive was published.
- **Identifier check:** `ge4f181f` is verified in the target kernel release string, but no public AOSP or BlackBerry commit with that identifier was verified. It must not be treated as a source commit.
- **Assessment:** **Exact ABG366 source remains unverified.** The search strengthens the negative-source record and removes two unsupported candidates; it does not establish nonexistence or rule out a private/vendor archive.

## F-012 — Additional Qualcomm KGSL vulnerability coverage

- **CVE-2018-5838:** The [Android July 2018 bulletin](https://source.android.com/docs/security/bulletin/2018-07-01/) classifies this as a high-severity elevation-of-privilege issue in the Qualcomm OpenGL ES driver. The target reports the later 2018-09-01 security patch level, whose bulletin says the associated prior patch-level issues should be included; the project has no vendor binary or source proof that this individual fix is present. This is an OpenGL/Qualcomm lead, not proof of a KGSL flaw or a root path.
- **CVE-2020-11261:** The [Android January 2021 bulletin](https://source.android.com/docs/security/bulletin/2021-01-01) lists a high-severity Qualcomm Display issue. [GitHub Security Lab’s advisory](https://securitylab.github.com/advisories/GHSL-2020-374-kgsl/) identifies an incorrect range check in `kgsl_iommu_set_svm_region`, reached through `IOCTL_KGSL_MAP_USER_MEM`, and says it was fixed in the January 2021 bulletin. In the ABY299 source, `kgsl_iommu_set_svm_region()` uses the same two endpoint checks at `drivers/gpu/msm/kgsl_iommu.c:2198-2207`, and the source exposes the relevant user-memory ioctl paths. This makes the issue **plausible for ABY299, unknown for ABG366**; it is not binary or exploitability proof.
- **CVE-2020-11239:** [GitHub Security Lab’s advisory](https://securitylab.github.com/advisories/GHSL-2020-375-kgsl/) describes a KGSL use-after-free in `kgsl_ioctl_gpuobj_import`/`kgsl_ioctl_map_user_mem`, but explicitly analyzes the `coral-4.14` branch and says the issue appears tied to the post-4.12 ION ABI. ABY299 is a 3.18.71 tree with different ION-era code, so applicability to ABG366 is **unknown but not directly transferable**. No exploit code was copied or run.
- **CVE-2021-1905:** The [May 2021 Android bulletin](https://source.android.com/docs/security/bulletin/2021-05-01) lists it as a high-severity Qualcomm Display issue and notes indications of limited targeted exploitation. Its exact ABG366 applicability remains the separate F-006/F-010 assessment: plausible from the ABY299 pattern, unverified for the target binary.
- **Assessment boundary:** These advisories identify candidate code paths and patch dates. They do not establish that ABG366 retained any specific flaw, that `/dev/kgsl-3d0` is usable by an unprivileged app on this device, or that temporary root is feasible.

## F-013 — ABG366 binary build-lineage strings

- **Direct observations:** The exact decompressed ABG366 kernel contains DWARF/source-path strings under `drivers/gpu/msm/` naming the internal path `codeaurora-bb_release_avengers_tcl_2018_mr_aospo-msm8953-tcl_sfi_Main`. It also contains `CONFIG_KALLSYMS=y` and `CONFIG_KALLSYMS_ALL=y` in the embedded configuration.
- **Symbol evidence:** Ordinary string extraction exposes global KGSL names including `kgsl_get_unmapped_area`, `kgsl_mem_entry_destroy`, `kgsl_mmu_svm_range`, and `kgsl_mmu_*` helpers, but not a usable `kgsl_gpumem_vm_close` or `kgsl_iommu_set_svm_region` symbol. The raw Android ARM64 Image is not an ELF file, and the available host `objdump` lacks AArch64 support; no verified symbol addresses or function disassembly were obtained.
- **Source-discovery check:** Exact searches for the internal build-lineage string produced no public source result. It is a useful provenance lead, not a public source reference or commit identifier.
- **Assessment:** The binary preserves more build metadata than previously recorded and may support future kallsyms-aware analysis, but it still does not establish whether ABG366 contains the ABY299 CVE-2020-11261/CVE-2021-1905 patterns or their fixes.

## Evidence rules
