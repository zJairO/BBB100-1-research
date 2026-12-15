# Security research findings

**Snapshot date:** 2026-12-15. Public-source findings, the owner-provided ADB profile, direct read-only ADB observations, and bounded authorized KGSL probes on the actual BBB100-1. No exploit or root test has been performed, and the root outcome remains **unresolved**.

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
- **Related-source limitation:** It remains invalid to transfer ABY299’s complete source tree or exploitability conclusion to ABG366. F-014 supplies a reproducible exact-binary comparison for these two code patterns, but an ABG366 source archive/commit is still needed to establish vendor patch lineage and broader driver equivalence.

## F-006 — KGSL static assessment against CVE-2021-1905

- **Advisory evidence:** [Android Security Bulletin—May 2021](https://source.android.com/docs/security/bulletin/2021-05-01) identifies CVE-2021-1905 as a high-severity Qualcomm Display issue. [Google Project Zero’s analysis](https://googleprojectzero.github.io/0days-in-the-wild/0day-RCAs/2021/CVE-2021-1905.html) describes a Qualcomm Adreno GPU memory-mapping use-after-free, states that versions before the 2021-05-01 patch level are affected, and identifies two relevant patch changes: correct accounting in `kgsl_gpumem_vm_close` and locking of `struct kgsl_mem_entry` memory-descriptor state.
- **Source observation in ABY299:** In `drivers/gpu/msm/kgsl.c`, `kgsl_gpumem_vm_close()` unconditionally sets `entry->memdesc.useraddr = 0` and then drops the entry reference. `get_mmap_entry()` separately treats `useraddr != 0` as the “already mapped” check. `struct kgsl_mem_entry` contains no lock protecting `memdesc` in the inspected definition. This is materially consistent with the unpatched code pattern described by Project Zero.
- **Assessment:** **The relevant pre-fix code pattern is confirmed in the exact ABG366 image by F-014.** This remains a static code finding, not exploitability proof, not evidence of a root primitive, and not evidence that ABG366 exposes the vulnerable device node to an unprivileged caller. The owner-reported 2018-09-01 patch level predates the public 2021-05-01 fix, but patch dates alone do not establish the full vendor patch history.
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
- **Security interpretation:** The configuration confirms meaningful kernel hardening and KGSL/IOMMU enablement. Later binary analysis now confirms a corresponding pre-fix KGSL pattern in the exact image (F-014), but those mitigations and code observations do not establish reachability, exploitability, or temporary root.
- **Safety boundary:** Analysis was offline/static. No boot image was flashed, booted, or modified; the large archive and extracted artifacts remain outside the repository.

## F-010 — Initial ABG366 binary-level KGSL comparison limit

- **Reference behavior:** [Project Zero’s CVE-2021-1905 analysis](https://googleprojectzero.github.io/0days-in-the-wild/0day-RCAs/2021/CVE-2021-1905.html) identifies two relevant changes: `kgsl_gpumem_vm_close()` must account for shared VMAs, and KGSL memory-descriptor state needs locking. The public Android kernel history also shows the later locking change adding a lock to `struct kgsl_memdesc` and protecting GPU-address state in the SVM path ([commit diff](https://android.googlesource.com/kernel/msm/+/ec3c8cf016991818ca286c4fd92255393c211405^!/)).
- **ABG366 observations at the time:** Ordinary `strings` inspection exposed `kgsl_get_unmapped_area`, `kgsl_mem_entry_destroy`, and `useraddr` trace strings, but no usable function mapping. This limitation was superseded by the KALLSYMS reconstruction in F-014.
- **Assessment:** This was an interim limitation, not the final binary verdict. The later result is documented separately so the evidence trail remains chronological.
- **Safety boundary:** Only offline extraction and inspection were performed. No kernel code, exploit, fuzzing, device interaction, or firmware modification was used.

## F-011 — Additional exact-source discovery checks

- **Official repository check:** An authenticated `git ls-remote --heads --tags` against [BlackBerry’s official Android kernel repository](https://github.com/blackberry/android-linux-kernel) returned the MSM8953 branch `msm8953/ABY299` at `a3ca3a86bcbb541083c47743cd26dd2be15f23e8`; no `ABG366` MSM8953 branch was returned. The repository is now archived/read-only, which limits future upstream updates but does not itself prove that no separate archive exists.
- **Rejected candidate:** The previously suggested `blackberry/blackberry-keyone-kernel` repository returned Git “repository not found” and HTTP 404. It is not evidence of an exact source tree.
- **Historical lead:** Official repository issue [#4](https://github.com/blackberry/android-linux-kernel/issues/4), opened 2017-12-08 under “No sources for KEYone/Motion/Aurora,” documents a contemporaneous source-availability concern. It does not prove that no later ABG366 archive was published.
- **Identifier check:** `ge4f181f` is verified in the target kernel release string, but no public AOSP or BlackBerry commit with that identifier was verified. It must not be treated as a source commit.
- **Assessment:** **Exact ABG366 source remains unverified.** The search strengthens the negative-source record and removes two unsupported candidates; it does not establish nonexistence or rule out a private/vendor archive.

## F-012 — Additional Qualcomm KGSL vulnerability coverage

- **CVE-2018-5838:** The [Android July 2018 bulletin](https://source.android.com/docs/security/bulletin/2018-07-01/) classifies this as a high-severity elevation-of-privilege issue in the Qualcomm OpenGL ES driver. The target reports the later 2018-09-01 security patch level, whose bulletin says the associated prior patch-level issues should be included; the project has no vendor binary or source proof that this individual fix is present. This is an OpenGL/Qualcomm lead, not proof of a KGSL flaw or a root path.
- **CVE-2020-11261:** The [Android January 2021 bulletin](https://source.android.com/docs/security/bulletin/2021-01-01) lists a high-severity Qualcomm Display issue. [GitHub Security Lab’s advisory](https://securitylab.github.com/advisories/GHSL-2020-374-kgsl/) identifies an incorrect range check in `kgsl_iommu_set_svm_region`, reached through `IOCTL_KGSL_MAP_USER_MEM`, and says it was fixed in the January 2021 bulletin. The ABY299 source uses the same two endpoint checks at `drivers/gpu/msm/kgsl_iommu.c:2198-2207`; F-014 now shows the same control-flow pattern in the exact ABG366 binary. The code-pattern applicability is therefore **confirmed for the image; exploitability and device exposure remain unknown**.
- **CVE-2020-11239:** [GitHub Security Lab’s advisory](https://securitylab.github.com/advisories/GHSL-2020-375-kgsl/) describes a KGSL use-after-free in `kgsl_ioctl_gpuobj_import`/`kgsl_ioctl_map_user_mem`, but explicitly analyzes the `coral-4.14` branch and says the issue appears tied to the post-4.12 ION ABI. ABY299 is a 3.18.71 tree with different ION-era code, so applicability to ABG366 is **unknown but not directly transferable**. No exploit code was copied or run.
- **CVE-2021-1905:** The [May 2021 Android bulletin](https://source.android.com/docs/security/bulletin/2021-05-01) lists it as a high-severity Qualcomm Display issue and notes indications of limited targeted exploitation. F-014 confirms the relevant pre-fix `kgsl_gpumem_vm_close` store in the exact ABG366 image; the remaining reachability, race, mitigation, and root-feasibility questions are unresolved.
- **Assessment boundary:** These advisories identify candidate code paths and patch dates. They do not establish that ABG366 retained any specific flaw, that `/dev/kgsl-3d0` is usable by an unprivileged app on this device, or that temporary root is feasible.

## F-013 — ABG366 binary build-lineage strings

- **Direct observations:** The exact decompressed ABG366 kernel contains DWARF/source-path strings under `drivers/gpu/msm/` naming the internal path `codeaurora-bb_release_avengers_tcl_2018_mr_aospo-msm8953-tcl_sfi_Main`. It also contains `CONFIG_KALLSYMS=y` and `CONFIG_KALLSYMS_ALL=y` in the embedded configuration.
- **Symbol evidence at the time:** Ordinary string extraction exposed global KGSL names including `kgsl_get_unmapped_area`, `kgsl_mem_entry_destroy`, `kgsl_mmu_svm_range`, and `kgsl_mmu_*` helpers, but not a usable `kgsl_gpumem_vm_close` or `kgsl_iommu_set_svm_region` symbol. The later KALLSYMS-aware reconstruction and disassembly are documented in F-014.
- **Source-discovery check:** Exact searches for the internal build-lineage string produced no public source result. It is a useful provenance lead, not a public source reference or commit identifier.
- **Assessment:** The binary preserves more build metadata than previously recorded. The KALLSYMS-aware result is now documented in F-014; this finding’s earlier “not yet” conclusion is superseded.

## F-014 — KALLSYMS reconstruction of exact ABG366 KGSL functions

- **Method:** An isolated `/tmp` installation of `vmlinux-to-elf` 1.4.0 reconstructed the exact decompressed kernel (`3fc20560a9d46408024597b0cf5657112082100913f53ca5e0084f587b4bba60`) as an AArch64 ELF. The tool reported 128,492 KALLSYMS symbols and inferred image base `0xffffffc000080000`; the recovered ELF was checked with `readelf` as AArch64. The inferred base is an analysis address, not a runtime address claim.
- **CVE-2021-1905 function:** `kgsl_gpumem_vm_close` was recovered at `0xffffffc000511914`. Its instructions load the VMA’s private entry, store zero at entry offset `0x20`, then decrement the entry reference count atomically. The ABY299 layout places `entry->memdesc.useraddr` at that offset, and its source function performs the same `entry->memdesc.useraddr = 0` followed by `kgsl_mem_entry_put(entry)`. No lock operation appears in this short function. This confirms the relevant pre-fix mapping-state pattern in the exact ABG366 image.
- **CVE-2020-11261 function:** `kgsl_iommu_set_svm_region` was recovered at `0xffffffc00052a084`. Its control flow computes and checks the start endpoint, computes `gpuaddr + size`, checks that endpoint, then enters the page-table range search and insertion path. The recovered function does not show a separate full-interval/global-range or integer-wrap check before insertion, matching the ABY299 source pattern and the public advisory’s concern.
- **Related symbols:** The recovery also identified `_gpu_set_svm_region.isra.27`, `kgsl_get_unmapped_area`, `kgsl_ioctl_gpuobj_import`, `kgsl_ioctl_map_user_mem`, and `kgsl_mem_entry_destroy`, confirming that the relevant KGSL paths are present in the exact image.
- **Assessment:** **Exact code-pattern presence confirmed; exploitability remains unresolved.** This is substantially stronger than a related-source inference, but it does not prove that an unprivileged app can reach the paths under ABG366 SELinux/device policy, that the necessary race or allocation conditions can be achieved, or that temporary root follows.
- **Safety boundary:** The work was static reconstruction and disassembly only. No kernel code was executed, no exploit was copied or run, and no device or firmware was modified.

## F-015 — Exact ABG366 SELinux policy permits KGSL device access

- **Artifact:** The boot ramdisk extracted from the verified ABG366 archive contains a compiled SELinux policy (`sepolicy`, identified as SELinux policy v30) plus the platform and non-platform context files. The policy was analyzed offline with SETools 4.5.1 extracted into a temporary directory; no device policy was queried.
- **Context mapping:** `nonplat_file_contexts` labels `/dev/kgsl-3d0` as `u:object_r:gpu_device:s0`. The same policy includes `untrusted_app`, `untrusted_app_25`, `priv_app`, `platform_app`, and `shell` application domains in the seapp contexts.
- **Allow rules:** `sesearch -A` reports `allow` rules from each of those domains to `gpu_device:chr_file` including `open`, `read`, `write`, `ioctl`, `map`, `getattr`, and `lock` (with `append` also present). This is stronger than merely finding a device label: the compiled policy does not itself deny those basic character-device operations for those domains.
- **Node-creation caveat:** The exact ramdisk `ueventd.rc` contains an explicit `0666` rule for `/dev/kgsl`, while the context file labels `/dev/kgsl-3d0`; the ramdisk alone did not prove node creation.
- **Runtime update:** Direct read-only ADB on 2026-12-15 observed `/dev/kgsl-3d0` on the exact target with mode `0666`, context `u:object_r:gpu_device:s0`, and major/minor `239,0`; `/proc/devices` names major `239` `kgsl`. This resolves the node-existence question despite the ramdisk rule mismatch.
- **Assessment:** **Policy and device-node reachability are now supported, but ioctl behavior and exploitability remain unresolved.** The result does not prove that a caller’s arguments are accepted, that the relevant race or range condition can be achieved, or that the code yields a memory-corruption or privilege-escalation primitive. It does not establish temporary root.
- **Safety boundary:** This was offline extraction and policy parsing only. No application, ioctl, exploit, fuzzing, or physical-device interaction was performed.

## F-016 — Exact ABG366 image contains the relevant KGSL ioctl handlers

- **Direct observations:** The recovered ELF contains `kgsl_ioctl_map_user_mem` at `0xffffffc000514bc0`, `kgsl_ioctl_gpuobj_import` at `0xffffffc00051458c`, and `kgsl_ioctl_map_user_mem_compat` at `0xffffffc00052e130`. AArch64 disassembly shows the compat wrapper calling the native `kgsl_ioctl_map_user_mem` handler.
- **Assessment:** **The relevant handlers are compiled into the exact ABG366 image.** This narrows the remaining reachability question, but does not prove that a particular ioctl number dispatches to them under the active KGSL file operations, that user-controlled arguments pass validation, or that the code yields a memory-corruption or privilege-escalation primitive. The policy result in F-015 supports basic device access, but is not a runtime ioctl test.
- **Safety boundary:** Only offline ELF symbol inspection and disassembly were performed. No ioctl, application, exploit, fuzzing, or physical-device interaction was performed.

## F-017 — Exact ABG366 KGSL file-operations and ioctl dispatch

- **File-operations evidence:** In the recovered ELF, the `kgsl_fops` object contains pointers to `kgsl_ioctl` (`0xffffffc00051d50c`) and `kgsl_compat_ioctl` (`0xffffffc00052e2bc`); its other relevant entries point to `kgsl_mmap`, `kgsl_open`, and `kgsl_release`. This statically connects the device’s file-operations object to the generic KGSL ioctl path.
- **Dispatch evidence:** The `kgsl_ioctl_funcs` table begins at `0xffffffc000dde838`. Its decoded entries include command `0xc0300915` at index `0x15`, targeting `kgsl_ioctl_map_user_mem`, and command `0xc0200948` at index `0x48`, targeting `kgsl_ioctl_gpuobj_import`. The `kgsl_ioctl` disassembly passes this table and length `0x4d` to the generic helper, which indexes by the ioctl number field before invoking the selected function.
- **Assessment:** **The relevant vulnerable-code routes are statically connected from KGSL file operations through generic ioctl dispatch in the exact ABG366 image.** This is materially stronger than symbol presence alone. It still does not establish that `/dev/kgsl-3d0` is present on the running phone, that a caller’s arguments pass all checks, that the required race or memory conditions are achievable, or that the route provides temporary root.
- **Safety boundary:** This was offline ELF data decoding and disassembly only. No ioctl, application, exploit, fuzzing, or physical-device interaction was performed.

## F-018 — Exact ABG366 map-user-memory route reaches SVM setup

- **Direct call-chain evidence:** In the exact `kgsl_ioctl_map_user_mem` disassembly, conditional branches call `kgsl_setup_dmabuf_useraddr` and `kgsl_setup_anon_useraddr`. The recovered `kgsl_setup_anon_useraddr` at `0xffffffc0005110c8` directly calls `kgsl_mmu_set_svm_region` at `0xffffffc000525e5c`. That MMU function dispatches to backend operations through an indirect function pointer; the exact image separately contains `kgsl_iommu_set_svm_region` at `0xffffffc00052a084`.
- **Assessment:** **The confirmed SVM code is statically connected to the registered `IOCTL_KGSL_MAP_USER_MEM` route for the relevant branch.** This is a code-reachability result, not runtime reachability: the required memory type, flags, addresses, allocation state, backend initialization, and argument checks were not exercised. It does not establish memory corruption, privilege escalation, or temporary root.
- **Safety boundary:** Only offline AArch64 disassembly and symbol/call-target analysis were performed. No ioctl, application, exploit, fuzzing, or physical-device interaction was performed.

## F-019 — Exact ABG366 MMU dispatch selects the IOMMU SVM backend

- **Direct data evidence:** The recovered `kgsl_iommu_ops` table at `0xffffffc00154c9d0` contains the concrete function pointer `kgsl_iommu_set_svm_region` (`0xffffffc00052a084`) in its SVM operation slot. The neighboring entries resolve to the same image’s IOMMU map, unmap, range, and address helpers.
- **Assessment:** **The conditional map-user-memory-to-SVM path resolves to the concrete IOMMU implementation in the exact image.** This removes the remaining ambiguity about which backend is selected by the indirect MMU operation. It still does not prove that the target’s runtime driver initialized this table, that a caller can reach the branch with accepted arguments, or that the code is exploitable or yields temporary root.
- **Safety boundary:** Only offline ELF data decoding and symbol analysis were performed. No ioctl, application, exploit, fuzzing, or physical-device interaction was performed.

## F-020 — Exact ABG366 VMA lifecycle connects `mmap` to the close handler

- **VMA operation table:** The recovered `kgsl_gpumem_vm_ops` object at `0xffffffc00154a2d0` contains pointers to `kgsl_gpumem_vm_open` (`0xffffffc00050f414`), `kgsl_gpumem_vm_close` (`0xffffffc000511914`), and `kgsl_gpumem_vm_fault` (`0xffffffc00050f45c`).
- **Assignment evidence:** In the exact `kgsl_mmap` disassembly, the code constructs `0xffffffc00154a2d0` and stores it at the VMA operation-field offset used by the surrounding mapping code. This statically connects the mapped VMA lifecycle to the recovered close function that clears `entry->memdesc.useraddr`.
- **Assessment:** **The CVE-2021-1905-related close pattern is connected to the exact image’s `mmap` lifecycle, not merely present as an unused function.** This still does not prove multiple-VMA timing, reference-count failure, use-after-free, memory corruption, or temporary root.
- **Safety boundary:** Only offline ELF data decoding and AArch64 disassembly were performed. No mmap, ioctl, application, exploit, fuzzing, or physical-device interaction was performed.

## F-021 — Exact ABG366 shared mapping state matches the pre-fix race shape

- **State check:** In the exact `get_mmap_entry` disassembly, the shared `entry->memdesc.useraddr` field (entry offset `0x20` in the recovered layout) is tested and a nonzero value returns `-EBUSY`; a successful lookup returns a referenced `kgsl_mem_entry`.
- **VMA/reference sequence:** The exact `kgsl_mmap` path stores the entry in `vma->vm_private_data`; `kgsl_gpumem_vm_open` atomically increments the entry reference; and `kgsl_gpumem_vm_close` stores zero to the same shared `useraddr` field before atomically dropping a reference. The related ABY299 source expresses the same sequence in `kgsl.c`.
- **Assessment:** **ABG366 contains the complete pre-fix shared-state sequence associated with the CVE-2021-1905 race description.** This supports a target-specific vulnerable-code assessment, but not a successful race, use-after-free, arbitrary memory access, privilege escalation, or temporary root. The missing evidence is runtime scheduling/allocation behavior and a safe, authorized reproduction—which remains outside the current approval scope.
- **Safety boundary:** Only offline ELF disassembly and comparison with the already-held related source were performed. No race, mmap, ioctl, application, exploit, fuzzing, or physical-device interaction was performed.

## F-022 — Direct read-only ADB confirms runtime KGSL node exposure

- **Evidence:** On 2026-12-15, the connected device selected by its USB-target serial reported `BBB100-1`, build `ABG366`, kernel `3.18.71-perf-ge4f181f`, Android `8.1.0` / API `27`, security patch `2018-09-01`, and SELinux `Enforcing`. The serial is not stored in the repository.
- **KGSL node:** `ls -lZ` reported `/dev/kgsl-3d0` as character device mode `0666`, owner/group `system:system`, context `u:object_r:gpu_device:s0`, major/minor `239,0`; `/proc/devices` reported major `239 kgsl`. `/sys/class/kgsl/kgsl-3d0` existed and resolved to `/sys/devices/soc/1c00000.qcom,kgsl-3d0/kgsl/kgsl-3d0`. The `shell` domain was denied reads of the listed GPU model, clock, `dev`, and timestamp attributes. `/dev/kgsl` and `/dev/dri/card0` were absent in the same listing.
- **Access checks:** `test -r` and `test -w` returned success for the shell domain, while `test -x` returned failure. `stat` independently reported a character device with mode `666`, owner/group `system:system`, and major `0xef` (239). These were path-permission/metadata checks only; the node was not opened.
- **Assessment:** **The exact target exposes the KGSL node required by the statically connected routes, and its mode/context are consistent with the compiled policy.** This materially strengthens runtime reachability. F-024 and F-025 later record controlled shell-domain `open`/ioctl and one valid map behavior; race, range-impact, and privilege results remain unresolved.
- **Safety boundary:** Only read-only ADB property, identity, metadata, and path-listing commands were used. No device node was opened, no ioctl was issued, and no firmware or persistent state was changed.

## F-023 — Exact map-user-memory handler separates address and DMA-BUF branches

- **Direct disassembly:** The exact `kgsl_ioctl_map_user_mem` loads the user-memory type from the request, compares the normalized value against the address and ION/DMA-BUF cases, and conditionally calls `kgsl_setup_anon_useraddr` or `kgsl_setup_dmabuf_useraddr`. The address branch is the one that reaches the SVM path documented in F-018/F-019; the DMA-BUF branch follows a separate attachment/setup path.
- **SVM condition:** The exact `kgsl_setup_anon_useraddr` rejects zero or non-page-aligned size/offset combinations. It tests the memory-descriptor CPU-map flag (the related ABY299 header names it `KGSL_MEMFLAGS_USE_CPU_MAP`) before calling `kgsl_mmu_set_svm_region`; when that flag is absent, it follows the anonymous-page setup path instead.
- **Related-source interpretation:** The ABY299 public header names the corresponding user-memory enum values as `ADDR` and `ION`/`DMABUF`. This labels the branches for analysis only; it does not prove the entire ABG366 request structure or validation logic is source-identical to ABY299.
- **Assessment:** **The exact binary now has a statically delimited SVM-entry branch and its key validation gate, which is sufficient to define the scope of a future authorized behavior test.** No request was constructed or sent, and no conclusion about accepted arguments, memory corruption, or privilege escalation follows from branch presence alone.
- **Safety boundary:** Offline disassembly and comparison with the already-held public header only. No device node was opened and no ioctl, mmap, exploit, or fuzzing was performed.

## F-024 — Authorized benign KGSL open and property ioctl succeed as `shell`

- **Method:** After explicit authorization, a self-written static AArch64 helper was copied temporarily to `/data/local/tmp` and executed once through ADB as `uid=2000(shell)`. The helper performed `open(O_RDONLY, "/dev/kgsl-3d0")`, `IOCTL_KGSL_DEVICE_GETPROPERTY` (`0xc0180902`, property `KGSL_PROP_DEVICE_INFO`), and `close`. No memory-management ioctl, mmap, malformed input, exploit, or fuzzing was used.
- **Direct result:** `open_rc=0 ioctl_rc=0 close_rc=0`. The returned fields were `device_id=1`, `chip_id=0x05000600`, `mmu_enabled=256`, `gpu_id=0`, `gmem_base=0x0`, and `gmem_size=139264`. The helper was removed and device-side absence was verified.
- **Assessment:** **The exact target accepts a benign KGSL open and property ioctl from the ADB shell domain.** This confirms runtime file-operation entry and a working generic ioctl response, strengthening the static dispatch result. It does not establish ordinary-app reachability, `MAP_USER_MEM` argument acceptance, SVM behavior, the VMA race, memory corruption, privilege escalation, or temporary root. The raw property fields are not treated as independently validated hardware identity.
- **Safety boundary:** The probe was narrowly scoped and reversible. No memory was allocated or mapped through KGSL, no exploit code was used, and the temporary helper was cleaned up.

## F-025 — One valid `MAP_USER_MEM` request succeeds; explicit free returns `EINVAL`

- **Method:** After explicit authorization, a self-written static AArch64 helper made one valid address/SVM request through `IOCTL_KGSL_MAP_USER_MEM` (`0xc0300915`) using one 4096-byte anonymous page, zero offset, page-aligned size, the address memory type, and the CPU-map flag. It immediately attempted `IOCTL_KGSL_SHAREDMEM_FREE`, then called `munmap` and `close`. No malformed input, repetition, concurrency, or race was used.
- **Direct result:** `map_rc=0`, returned `gpuaddr=0x4cfe621000`, `free_rc=-1`, `free_errno=22 (EINVAL)`, `munmap_rc=0`, and `close_rc=0`. The helper process and file were absent after cleanup verification; the device remained SELinux `Enforcing` with `/dev/kgsl-3d0` present.
- **Assessment:** **A valid `MAP_USER_MEM` address/SVM request is accepted by the exact target from the ADB shell domain.** This confirms runtime argument acceptance past the initial route for one normal request and materially strengthens the static SVM reachability result. The explicit legacy free failure is an unresolved cleanup behavior; no alternative cleanup ioctl or workaround was attempted. This does not establish the CVE-2020-11261 range condition, memory corruption, race behavior, privilege escalation, or temporary root.

## F-026 — Exact free path explains the observed `EINVAL` gate

- **Direct disassembly:** In the exact recovered ABG366 ELF, `kgsl_ioctl_sharedmem_free` calls `kgsl_sharedmem_find` and initializes its return value to `-EINVAL`. `kgsl_sharedmem_find` first calls `kgsl_mmu_gpuaddr_in_range`; if that check is false, it returns `NULL` without scanning the process entry table. The free ioctl therefore returns `-EINVAL` for a GPU address rejected by the pagetable range predicate.
- **Related exact path:** The exact image's `kgsl_iommu_addr_in_range` implements three interval checks using the pagetable's stored ranges. The valid probe returned a user virtual address (`0x4cfe621000`) as its SVM `gpuaddr`; the observed `SHAREDMEM_FREE` `EINVAL` is consistent with that address failing the generic range gate rather than proving that the map entry was absent or that the process cleanup failed.
- **Assessment:** **The unexpected free result now has a target-specific static explanation, but not a complete runtime proof of the configured bounds or post-exit resource state.** This explains why the result must not be treated as a confirmed vulnerability or as evidence that an alternative free path is required. No additional device operation was performed.
- **Safety boundary:** The test was one-shot and bounded to a page-sized valid mapping. No malformed range, repeated allocation, concurrent operation, exploit, or fuzzing was performed.

## F-027 — Exact ABG366 pagetable intervals place the returned SVM address outside the generic lookup ranges

- **Direct disassembly:** In the exact ELF, `_alloc_pt` initializes the normal 64-bit per-process IOMMU pagetable with `[0x500000000, 0x600000000)` for the ordinary VA interval, `[0x700000000, 0x800000000)` for 64-bit SVM, and `[0x300000, 0xbf000000)` for the compatible interval. `kgsl_iommu_addr_in_range` tests those stored intervals as half-open ranges.
- **Address comparison:** The valid shell-domain map returned `gpuaddr=0x4cfe621000`, a CPU user virtual address outside all three intervals. The exact `kgsl_iommu_set_svm_region` endpoint checks do not enforce the stored upper SVM bound, so the map can accept/register this address; `kgsl_sharedmem_find` later rejects it at the generic range gate.
- **Assessment:** **The `EINVAL` is explained by a target-specific map/free asymmetry consistent with the observed result.** This is driver-behavior evidence, not evidence of corruption, exploitability, or root. The interval reconstruction is static; no runtime pagetable dump was collected.

## F-028 — Ordinary `untrusted_app` reaches the node and completes one valid map

- **Method:** A disposable, minimally signed APK ran its driver operation inside its own application process. It used no root permission, privileged signature, system-app installation, `run-as`, SELinux change, helper process, retry, loop, malformed input, or alternative cleanup request.
- **Identity:** The process reported UID `10197` and SELinux domain `u:r:untrusted_app:s0:c512,c768`.
- **Direct result:** The application opened `/dev/kgsl-3d0` (`open_rc=42`), completed the previously validated one-page address/SVM `MAP_USER_MEM` request (`map_rc=0`, `gpuaddr_present=true`), then returned successfully from `munmap` and `close`. It did not issue `SHAREDMEM_FREE`.
- **Cleanup:** The package and process were absent after uninstall. The device remained SELinux `Enforcing`, and `/dev/kgsl-3d0` remained present with `gpu_device` context and mode `0666`.
- **Assessment:** **The KGSL route is application-reachable under the observed ABG366 conditions.** This proves only one valid map from an ordinary app domain; it does not prove the CVE-2020-11261 range impact, the CVE-2021-1905 VMA race, memory corruption, privilege escalation, or temporary root.

## F-029 — Returned SVM address is rejected by one ordinary-app KGSL `mmap` request

- **Method:** In a fresh disposable `untrusted_app` process, the helper opened the node, repeated one valid page-sized address/SVM map, and made exactly one KGSL file `mmap` request using the returned `gpuaddr` as its page offset. It did not access the mapped address, repeat the request, issue `SHAREDMEM_FREE`, or perform VMA splitting, concurrency, or race operations.
- **Direct result:** The map succeeded; the device-file `mmap` returned `-1` with `errno=22 (EINVAL)`. The ordinary anonymous-page `munmap` and file `close` succeeded. The package and process were absent after uninstall; SELinux remained `Enforcing` and `/dev/kgsl-3d0` remained present with `gpu_device` context and mode `0666`.
- **Assessment:** **The exact range gate is application-observable and rejects the returned CPU VA before a KGSL VMA is created.** This is consistent with F-027 and narrows the tested path; it neither rules out all valid KGSL mappings nor proves or disproves the separate CVE-2021-1905 lifecycle candidate.

## F-030 — Exact ABG366 VMA lifecycle connection and callback-evidence limit

- **Direct disassembly:** `get_mmap_entry` at `0xffffffc0005125d8` first tries `kgsl_sharedmem_find_id`, then falls back to `kgsl_sharedmem_find` on `pgoff << PAGE_SHIFT`; it checks memory callbacks, shared `useraddr`, and VMA length before returning a referenced entry. `kgsl_mmap` at `0xffffffc000512a04` stores the entry in VMA private data, installs the exact `kgsl_gpumem_vm_ops` table, and writes the VMA start to shared `useraddr`.
- **Callback sequence:** `kgsl_gpumem_vm_open` at `0xffffffc00050f414` increments the entry reference; `kgsl_gpumem_vm_close` at `0xffffffc000511914` clears shared `useraddr` before decrementing and possibly destroying the entry. This is the target-specific pre-fix race-shaped sequence.
- **Assessment:** **The lifecycle is statically connected, and GOAL 011 later verified one valid ID-based VMA creation and teardown.** That probe did not individually instrument `vm_open`, `vm_close`, or `vm_fault`; callback execution is therefore not independently proven by telemetry. Multiple VMAs, timing, use-after-free, memory corruption, privilege escalation, and temporary root remain unverified.

## F-031 — GOAL 005 vulnerability and mitigation matrix

- **Exact-target candidates:** CVE-2021-1905 and CVE-2020-11261 have target-specific pre-fix code-pattern evidence and reachable map-interface evidence, but neither has a demonstrated race, memory-corruption effect, privilege primitive, or root result. The returned-address device `mmap` is rejected before VMA creation.
- **Non-transferable or weak leads:** CVE-2020-11239 is tied by its public analysis to a different 4.14/post-4.12 ION ABI; CVE-2018-5838 lacks exact ABG366 component/fix proof; BBB100-2 reports target different builds. No exploit code was copied or run.
- **Mitigations:** Exact configuration confirms PAN, hardened usercopy, SELinux, IOMMU, Grsecurity hardening, forced module signatures, disabled user namespaces, and compatibility support. These may constrain impact but do not substitute for the missing KGSL fixes or prove exploitability is impossible.
- **Conclusion:** The target-specific posture is **reachable candidates with unresolved security impact**, not a root demonstration or a proof of safety.

## F-032 — GOAL 006 alternative-route assessment

The reviewed alternatives do not add a target-specific route: CVE-2020-11239 is tied to the published 4.14/post-4.12 ION path, CVE-2018-5838 lacks an ABG366 component/fix match, CVE-2023-33107 is a much later advisory with no ABG366 correspondence, and BBB100-2/BBB100-3 reports are different variants. The exact-image KGSL candidates remain unresolved; no payload or active test was performed.

## F-033 — GOAL 007–008 bounded decision

The minimum useful physical follow-up was a valid in-range VMA lifecycle observation, later completed as GOAL 011 under the standing owner authorization. GOAL 007 itself did not authorize execution. Consolidated classification remains unresolved for CVE-2021-1905 and CVE-2020-11261, and temporary root was not demonstrated.

## F-034 — GOAL 009 allocation succeeds; single VMA attempt stops at EACCES

- **Method:** Under the explicit one-session GOAL 009 authorization, a disposable `untrusted_app_25` process performed exactly one documented 4096-byte `IOCTL_KGSL_GPUMEM_ALLOC_ID` request, one file-backed writable `mmap` attempt using the returned ID offset, normal ID-based free, and close. No retry, malformed input, race, or exploit operation was used.
- **Direct result:** Allocation succeeded with `id=1`, `gpuaddr=0x300000`, and `mmapsize=4096`; the address is in the exact reconstructed compatible interval. The one `mmap` returned `EACCES` (`errno=13`), and no device VMA was established. ID free and close succeeded.
- **Assessment:** The allocation route is application-reachable and accepts a valid in-range request. The VMA lifecycle is **inconclusive**, because the diagnostic opened the descriptor read-only while requesting a writable mapping; the result is consistent with a generic file-permission boundary before driver VMA creation. The app was removed and post-test device health was verified. The permission-correct rerun was later covered by the standing owner authorization and completed as GOAL 011.

## F-035 — GOAL 010 explains EACCES before KGSL mmap

- **Offline source evidence:** The related 3.18 `do_mmap_pgoff()` checks `(prot & PROT_WRITE) && !(file->f_mode & FMODE_WRITE)` for `MAP_SHARED` and returns `-EACCES` before testing `file->f_op->mmap`. The GOAL 009 source opened the node without `O_RDWR` and requested `PROT_READ|PROT_WRITE` with `MAP_SHARED`.
- **Exact-target connection:** The ABG366 ELF contains `get_mmap_entry`, `kgsl_get_unmapped_area`, and `kgsl_mmap`; the related KGSL route resolves an ID offset and installs VMA state only after the generic mmap stage. The observed `EACCES` is strongly consistent with a pre-driver permission rejection, while the exact target's generic call boundary was not runtime-traced.
- **Decision:** A future single test may change only the open flags to `O_RDWR|O_CLOEXEC`, retaining the same ordinary app, 4096-byte allocation, ID offset, `mmapsize`, cleanup, and stop conditions. Physical execution was later covered by the standing owner authorization (2026-12-15) and completed as GOAL 011.

## F-036 — GOAL 011–013 correction and direction

- **Offline decision:** The only proposed correction to GOAL 009 is `O_RDWR|O_CLOEXEC`; allocation size, flags, ID offset, mapping protection, mapping count, cleanup, and app security context remain unchanged.
- **Conditional scope:** A successful future mapping would demonstrate ordinary VMA-path reachability only. A driver rejection would classify that specific boundary. Neither outcome alone would demonstrate CVE-2021-1905 impact, memory corruption, privilege escalation, or root.
- **Research direction:** CVE-2021-1905 and CVE-2020-11261 remain unresolved target-specific candidates; CVE-2020-11239 and later/different-variant routes remain excluded within their documented scopes. GOAL 011 later completed the corrected permission-correct VMA test under the standing owner authorization.

## F-037 — GOAL 014 artifact provenance reproduced

- **Hashes:** The local archive MD5, boot-image SHA-256, compressed/decompressed kernel SHA-256 values, and recovered-ELF SHA-256 match the previously recorded values. Local `readelf` identifies the recovered artifact as AArch64 and reproduces 128,492 symbol rows.
- **Identity:** Local boot-image strings reproduce `ABG366`, `BBB100-1`, `3.18.71-perf-ge4f181f`, and the 2018-08-30 build timestamp. Relevant KGSL symbols reappear at the recorded addresses.
- **Limit:** `vmlinux-to-elf` is not installed, so a fresh kernel-to-ELF reconstruction is explicitly blocked; no substitute tool was treated as equivalent.

## F-038 — GOAL 015 CVE-2021-1905 patch-state audit

The authoritative Project Zero analysis identifies two relevant patch themes: shared-VMA accounting in `kgsl_gpumem_vm_close()` and locking of shared memory-descriptor state. The exact ABG366 close/read/write sequence remains pre-fix-shaped, with no corresponding accounting or lock operation observed in the recovered functions. This supports **fix not observed in the compared sequence**, not a demonstrated use-after-free or root primitive.

## F-039 — GOAL 016 CVE-2020-11261 patch-state audit

The exact `kgsl_iommu_set_svm_region` retains the endpoint-check pattern and lacks an identified full-interval/global-overlap validation step. The GHSL advisory's later clarification limits the original exploit interpretation, so the result is **pre-fix pattern observed; security impact unresolved**, not confirmed code execution or root.

## F-040 — GOALS 017–018 independent decision

The independent audit confirms provenance, exact function identities, normal app reachability, and static patch-state observations, while correcting any implication that those facts prove exploitability. CVE-2021-1905 and CVE-2020-11261 remain unresolved; other reviewed routes stay excluded within defined scopes. At the time of this audit GOAL 011 had not yet been authorized; the later controlled attempt and its blocked-install result are recorded in F-041.

## F-041 — GOAL 011 stopped before the physical KGSL operation

- **Authorization and scope:** The owner standing authorization in `AGENTS.md` covered one bounded permission-correct VMA test on the owned BBB100-1 / ABG366. The disposable APK was built to use `O_RDWR | O_CLOEXEC`, while retaining the previously documented one-allocation/one-mmap parameters.
- **Direct result:** The APK passed local signature verification, but `adb install` blocked for approximately 90 seconds and was interrupted before launch. The package and process were absent afterward; no allocation, device `mmap`, free, close ioctl, race, malformed input, or exploit operation ran.
- **Health:** The target remained connected and boot-complete, with the expected model/build, SELinux `Enforcing`, `/dev/kgsl-3d0` present, and no bounded kernel-log health indicator. No VMA was created.
- **Assessment:** **Inconclusive for VMA reachability.** The stop condition is an installation/transport issue, not a driver result. Temporary root remains unverified.

## F-042 — Repeated bounded installation attempts still do not reach GOAL 011

- **Method:** After read-only diagnostics showed no pending package session and a healthy target, one identical reinstall attempt was made with a 45-second host timeout. No APK parameter, device setting, or test operation was changed.
- **Direct result:** The installer timed out with status `124`; `pm path`, package listing, and process checks showed no `com.zjairo.goal011`. The application did not launch and no KGSL request was issued.
- **Health:** ADB remained usable; boot completion stayed `1`, SELinux stayed `Enforcing`, `/dev/kgsl-3d0` remained present, and uptime advanced normally.
- **Assessment at that stage:** The installation/transport blocker was reproducible within two bounded attempts. The later corrected run is recorded in F-044; no interpretation of this historical failed setup attempt overrides that completed result.

## F-043 — First launch failed before native code due to APK packaging

- **Direct result:** The package eventually installed, but launch terminated with Android `UnsatisfiedLinkError`: `libgoal011probe.so` was not found in the native library directory. The process exited before `probe()` ran.
- **Assessment:** This is a test-artifact packaging failure, not a KGSL or device result. No allocation, `mmap`, privilege operation, or root test occurred. A corrected APK was built and verified offline with the native library under `lib/arm64-v8a/`; it remains uninstalled.

## F-044 — Permission-correct KGSL VMA path completes from untrusted_app

- **Method:** After correcting the APK packaging, one disposable `untrusted_app_25` process performed exactly one `O_RDWR | O_CLOEXEC` open, one 4096-byte `GPUMEM_ALLOC_ID` allocation, one writable shared device `mmap` using the returned ID offset, ordinary `munmap`, ID-based free, and close. No retry, loop, malformed input, concurrency, VMA split, race, or exploit operation was used.
- **Direct result:** Allocation succeeded with `id=1`, `gpuaddr=0x300000`, and `mmapsize=4096`. The device `mmap` returned success, followed by successful `munmap`, free, and close. The UI capture completed and displayed the sanitized return values.
- **Cleanup and health:** The app was force-stopped and uninstalled. Package/process absence was verified; the device remained boot-complete with SELinux `Enforcing`, `/dev/kgsl-3d0` present, and no bounded kernel-health indicator.
- **Assessment:** **Normal KGSL VMA reachability is verified from an ordinary app.** This narrows the prior `EACCES`/`EINVAL` results to their tested parameters and confirms no failure at the normal VMA path under the corrected descriptor mode. It does not demonstrate the CVE-2021-1905 race, memory corruption, privilege escalation, or temporary root.

## F-045 — GOALS 019–021 runtime and candidate assessments consolidated

- **GOAL 019:** GOAL 011 establishes one normal allocation-to-VMA-to-teardown lifecycle from `untrusted_app_25`. It does not individually instrument VMA callbacks, and it does not establish a lifetime failure.
- **GOAL 020:** The exact ABG366 image retains the compared pre-fix CVE-2021-1905 shared-state/reference pattern. Normal VMA reachability is verified, but security impact, race behavior, corruption, and privilege effect remain unresolved.
- **GOAL 021:** The exact image retains the CVE-2020-11261-associated endpoint-check pattern. The normal map and range-gate observations do not establish a malformed-range consequence or security impact.
- **Assessment:** Both exact-image candidates remain **unresolved**. No root, memory corruption, arbitrary access, or working exploit has been demonstrated.

## F-046 — GOAL 022 technical decision

- **Classification:** CVE-2021-1905 and CVE-2020-11261 remain unresolved with the evidence gaps stated in GOALS 020–021. CVE-2020-11239 remains ruled out only within the reviewed transfer scope; later/different-variant leads remain non-proof for BBB100-1.
- **Research direction:** Further work is justified only after exact ABG366 source/patch evidence or a newly documented, independently bounded non-destructive question. The successful GOAL 011 test must not be repeated, and no race, malformed input, corruption, or privilege test is justified by the current evidence.

## F-047 — GOAL 023 exact-source discovery result

- **Authenticated Git evidence:** Current refs for the official `blackberry/android-linux-kernel` repository expose `msm8953/ABY299` at `a3ca3a86bcbb541083c47743cd26dd2be15f23e8`; the filtered MSM8953/ABG366 check returned no `ABG366` branch. The same result was observed in three public mirrors/forks queried over SSH.
- **Public documentation evidence:** The official README describes the branch convention as `[platform]/[build number]`, and the repository's issue index includes the historical “No sources for KEYone/Motion/Aurora” issue. Neither establishes that no private or unindexed archive exists.
- **Artifact distinction:** Public ABG366 listings at HalabTech and AndroidFileHost are firmware/autoloader records. They do not provide a source tree or vendor patch manifest; the exact binary hashes and disassembly already recorded remain separate target-specific evidence.
- **Assessment:** No exact public ABG366 source snapshot or patch delta was verified. This narrows the source question but does not change either CVE assessment or prove non-exploitability.

## F-048 — GOAL 024 sequential fork/VMA probe returns EBUSY

- **Method:** A disposable static AArch64 probe ran once as the ADB `shell` domain. It opened `/dev/kgsl-3d0` `O_RDWR|O_CLOEXEC`, made one 4096-byte `GPUMEM_ALLOC_ID` allocation (`id=1`, `gpuaddr=0x300000`, `mmapsize=4096`), made one valid writable shared `mmap`, called `fork()` once, closed the descriptor and exited in the child, then made exactly one second `mmap` of the same allocation from the parent.
- **Direct result:** `mmap1=0`, `fork_rc` child pid and 0, `child_status=0x0`, `mmap2=-1` with `errno=16 (EBUSY)`, `free_rc=0`. Post-test health remained normal and the probe was removed.
- **Assessment:** The post-exit second mapping was rejected by the busy gate. The sequential fork trigger did not reproduce the shared-VMA accounting anomaly; the CVE-2021-1905 race shape still requires a concurrent close/map window and remains unresolved. No corruption, privilege change, crash, or root result was observed.

## F-049 — GOAL 025 cross-process close/map race returns EBUSY across 128 iterations

- **Method:** A disposable static AArch64 probe ran once as `shell`. For each of 128 iterations it made one 4096-byte `GPUMEM_ALLOC_ID` allocation, one valid `mmap`, and one `fork`; the child `munmap`ped its inherited mapping and exited, while the parent immediately attempted one second `mmap` of the same allocation.
- **Direct result:** every second `mmap` returned `errno=16 (EBUSY)`; `wins=0`. The process completed cleanly, the probe was removed, and post-test health remained normal (SELinux `Enforcing`, `/dev/kgsl-3d0` present, boot complete).
- **Assessment:** The bounded cross-process trigger did not defeat the shared `useraddr` busy gate. CVE-2021-1905 remains unresolved; the result does not establish or rule out a different race window. No corruption, privilege change, crash, or root result was observed.

## F-050 — GOAL 026 CVE-2020-11261 SVM overlap probe

- **Method:** A disposable static AArch64 probe ran once as `shell`. It opened `/dev/kgsl-3d0`, mapped two 4096-byte anonymous pages, and issued `IOCTL_KGSL_MAP_USER_MEM` with `KGSL_USER_MEM_TYPE_ADDR` and `KGSL_MEMFLAGS_USE_CPU_MAP` for page1, page1 again, and page2.
- **Direct result:** `map1_rc=0 gpuaddr=0xf1636e000`; `map2_same_rc=-1 errno=12 (ENOMEM)`; `map3_other_rc=0 gpuaddr=0xf1636d000`. Post-test health remained normal and the probe was removed.
- **Assessment:** Distinct out-of-interval pages are accepted, consistent with the missing interval validation, while re-mapping the same page is rejected with `ENOMEM`. No overlap primitive, corruption, privilege change, crash, or root result was observed.

## F-051 — Primary-source study of the exact CVE-2021-1905 and CVE-2020-11261 triggers

- **CVE-2021-1905 (Project Zero RCA):** two conditions. (1) State error: create a GPU shared mapping with multiple VMAs (e.g. by splitting a larger mapping), close one VMA so `kgsl_gpumem_vm_close` clears the shared `entry->memdesc.useraddr` while the other VMA remains; afterward `get_mmap_entry` returns the entry again in both `kgsl_mmap` and `kgsl_get_unmapped_area`. (2) Race: two processes sharing the GPU address space (e.g. a forked child after the KGSL fd is opened) map the same entry concurrently in `kgsl_get_unmapped_area`, which holds no lock on the shared entry.
- **CVE-2020-11261 (GHSL-2020-374):** the only check in `kgsl_iommu_set_svm_region` is `ADDR_IN_GLOBAL` on the start and end points; a request larger than the 20MB global region (`0xf8000000` / `0xfc000000`) can span that region and still pass, and the general lack of range checks allows overlapping IOMMU regions, exploitable like CVE-2023-33107. The GOAL 026 same-page overlap was therefore not the right vector.
- **CVE-2020-11239 (GHSL-2020-375):** confirmed tied to the 4.14/post-4.12 ION ABI (`kgsl_ioctl_gpuobj_import` ADDR path with dma-buf), so it remains not directly transferable to the 3.18 ABG366 tree.

## F-052 — GOAL 027 reproduces CVE-2021-1905 condition 1

- **Method:** A disposable static AArch64 probe ran once as `shell`. It made one three-page `GPUMEM_ALLOC_ID` allocation, one full `mmap`, split the VMA by unmapping the middle page, closed the left VMA, then re-mapped the full allocation.
- **Direct result:** the first follow-up used one page and returned `ERANGE` (probe length error); the corrected full-length follow-up returned `0` (success), and `free_rc=0`. Post-test health remained normal and the probe was removed.
- **Assessment:** The split-and-close sequence cleared the shared `entry->memdesc.useraddr` while a sibling VMA still referenced the entry, allowing a second mapping. This reproduces the documented CVE-2021-1905 state error (condition 1). It is not yet the two-process race and demonstrates no privilege primitive or root.

## F-053 — GOAL 028 two-process race: parent always wins, child always rejected

- **Method:** A disposable static AArch64 probe ran 256 bounded iterations of condition 1 plus a forked child and parent `mmap` of the full allocation, synchronized by a go pipe.
- **Direct result:** every iteration reported `parent=1(0) child=0`; no double-success and no crash. Post-test health remained normal and the probe was removed.
- **Assessment:** The go-signal ordering biased the race toward the parent, which re-set the shared `useraddr` before the child's lookup; the child errno was not recorded. The two-process race window was not fairly exercised, so condition 2 remains unresolved.

## F-054 — GOAL 029 wins the CVE-2021-1905 two-process race

- **Method:** A disposable static AArch64 probe ran up to 256 bounded iterations of condition 1 plus a fair shared-counter barrier, after which the parent and child `mmap`ed the full allocation concurrently; the child errno was captured.
- **Direct result:** iterations 0–28 reported `parent=1(0) child=0(16)` (child `EBUSY`), and iteration 29 reported `parent=1(0) child=1(0)`: both processes mapped the same entry. The loop stopped immediately; post-test health remained normal and the probe was removed.
- **Assessment:** The two-process race in `kgsl_get_unmapped_area` is winnable on ABG366. With GOAL 027, the full documented CVE-2021-1905 trigger (state error plus cross-process race) is reproduced. This establishes the use-after-free precondition but not a privilege primitive or root.

## F-055 — CVE-2021-1905 teardown path and cleanest UAF trigger

- **Reference accounting:** `kgsl_sharedmem_find_id` returns a referenced entry; the reference taken in `get_mmap_entry` is held until `kgsl_gpumem_vm_close` calls `kgsl_mem_entry_put`. `kgsl_gpumem_vm_close` also clears `entry->memdesc.useraddr` unconditionally.
- **UAF path:** after the two-process race maps the same entry, freeing the entry in one process (or its exit) drops the reference to zero and runs `kgsl_mem_entry_destroy` → `kgsl_sharedmem_free` → `kgsl_mmu_put_gpuaddr`, then `kfree(entry)`. The other process still holds a live VMA whose `vm_private_data` points to the freed entry; its later `kgsl_gpumem_vm_close` writes `memdesc.useraddr` and calls `kgsl_mem_entry_put` on freed memory.
- **ABY299 error path:** `kgsl_get_unmapped_area` puts the entry on its error branches after `get_mmap_entry`, matching Project Zero's hint about an error path calling `kgsl_iommu_put_gpuaddr` on a successfully allocated mapping; `kgsl_iommu_put_gpuaddr` calls `BUG()` when `_remove_gpuaddr` cannot find the address.
- **Device-test conclusion:** the smallest observable UAF is to win the race, free the allocation in the parent, and have the child `munmap` its still-live VMA; the observable is a kernel warning/oops, crash, or reboot.
- See also `docs/analysis/CVE-2021-1905-root-cause-review.md`, which frames the defect as object-lifetime versus mapping-lifetime versus shared-state conflation rather than a single missing reference.

## F-056 — GOAL 030 UAF trigger not reached in 256 attempts

- **Method:** A disposable static AArch64 probe repeated condition 1 plus the fair-barrier race up to 256 times and, on the first double-success, was designed to free the allocation in the parent before closing the parent VMAs while the child VMA was still alive.
- **Direct result:** no iteration produced a double-success; each iteration had exactly one winner and the other side returned `EBUSY`. The process finished cleanly, post-test health remained normal, and the probe was removed.
- **Assessment:** the UAF trigger was not reached because the race was not won in this run. The race is probabilistic (GOAL 029 won at iteration 29); more racers or more attempts would be needed. No kernel fault or root result was observed.

## F-057 — CVE-2021-1905 exploitation primitive in the exact ABG366 image

- **`kgsl_gpumem_vm_fault` (`0xffffffc00050f45c`):** loads `entry = vma->vm_private_data`, then `entry->memdesc.ops` at entry offset `0x58`, then `ops->vmfault` at ops offset `0x8`, and performs an indirect call (`blr`) to it. A freed and reallocated `kgsl_mem_entry` therefore yields a controlled indirect call through a fake `memdesc.ops` table.
- **`kgsl_mem_entry_destroy` (`0xffffffc000511474`):** calls `kgsl_sharedmem_free(&entry->memdesc)` (memdesc at entry offset `0x8`) and then `kfree(entry)`, so the object is a reallocatable slab allocation.
- **`kgsl_gpumem_vm_close` (`0xffffffc000511914`):** writes `entry->memdesc.useraddr = 0` at offset `0x20`, then atomically decrements the entry kref at offset `0x0`; an underflow traps with `brk #0x800` (kernel BUG).
- **Primitive:** the race can free `kgsl_mem_entry` while a stale VMA still references it. Reclaiming the slab object with a controlled `memdesc.ops` and faulting the stale VMA reaches the `blr ops->vmfault` indirect call — the standard function-pointer hijack for kernel execution. This is identified from disassembly only and has not been weaponized.
- This primitive is downstream of the root cause documented in `docs/analysis/CVE-2021-1905-root-cause-review.md`.

## F-058 — GOAL 031 multi-racer win and free-before-close with no visible fault

- **Method:** A disposable static AArch64 probe raced four processes (parent plus three children) on the same entry after condition 1 and, on the first iteration with at least two winners, freed the allocation in the parent while the children delayed their unmap.
- **Direct result:** iteration 86 produced two winners; `GPUMEM_FREE_ID` returned 0, the trigger ran, and the probe completed with no crash, hang, or reboot. Post-test health normal (boot complete, SELinux `Enforcing`, node present, uptime unchanged).
- **Assessment:** the free-before-close sequence executed but produced no observable kernel fault. The use-after-free did not demonstrably fault in this order; converting it to the `vm_fault` indirect-call primitive requires a reliable reclaim, which is not yet demonstrated.
