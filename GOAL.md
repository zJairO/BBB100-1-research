# GOAL 001 — BBB100-1 Android-level temporary root research

**Status:** COMPLETE — evidence-based assessment remains **UNRESOLVED** (2026-12-15). GOALS 014–018 completed offline except for GOAL 014's explicitly blocked fresh converter rerun; GOAL 011 completed one permission-correct normal VMA lifecycle after bounded installation diagnostics. **No root access has been demonstrated on the target BBB100-1.**

## Canonical status

| Goal | Status | Result |
| --- | --- | --- |
| 001 | COMPLETE | Evidence-based assessment; temporary root UNRESOLVED |
| 003 | COMPLETE | KGSL application reachability and exact VA/SVM reconstruction |
| 004 | COMPLETE | Exact KGSL mapping and VMA semantics |
| 005 | COMPLETE | Vulnerability and mitigation matrix |
| 006 | COMPLETE | Alternative-route assessment |
| 007 | COMPLETE | Bounded validation proposal (gate later superseded) |
| 008 | COMPLETE | Consolidated technical assessment |
| 009 | COMPLETE | Allocation succeeded; VMA attempt stopped at EACCES |
| 010 | COMPLETE | Offline permission assessment |
| 011 | COMPLETE | Permission-correct VMA lifecycle verified |
| 012 | COMPLETE | Conditional KGSL feasibility decision |
| 013 | COMPLETE | Research direction and root-feasibility decision |
| 014 | COMPLETE (converter rerun BLOCKED) | Exact-binary reproducibility |
| 015 | COMPLETE | CVE-2021-1905 patch audit |
| 016 | COMPLETE | CVE-2020-11261 patch audit |
| 017 | COMPLETE | Independent evidence audit |
| 018 | COMPLETE | Feasibility decision |
| 019 | COMPLETE | Runtime evidence consolidation |
| 020 | COMPLETE | CVE-2021-1905 security assessment |
| 021 | COMPLETE | CVE-2020-11261 SVM assessment |
| 022 | COMPLETE | Consolidated technical decision |
| 023 | COMPLETE | Exact source/patch discovery (negative) |
| 024 | COMPLETE | CVE-2021-1905 sequential fork/VMA probe (post-exit second map EBUSY) |
| 025 | COMPLETE | CVE-2021-1905 cross-process race probe (128 iterations EBUSY) |
| 026 | COMPLETE | CVE-2020-11261 SVM overlap probe (out-of-range accepted, same-page ENOMEM) |
| 027 | COMPLETE | CVE-2021-1905 condition 1 reproduced (split+close clears useraddr) |
| 028 | COMPLETE | CVE-2021-1905 two-process race (biased barrier; parent always won) |
| 029 | COMPLETE | CVE-2021-1905 race won (both processes mapped same entry) |
| 030 | COMPLETE | CVE-2021-1905 UAF trigger attempt (race not won in run) |
| 031 | COMPLETE | CVE-2021-1905 multi-racer UAF trigger (2 winners, no visible fault) |

## Canonical candidate classification

| Candidate | Classification | Minimum missing evidence |
| --- | --- | --- |
| CVE-2021-1905 / KGSL VMA lifetime | Unresolved | Security-relevant lifetime behavior beyond one normal lifecycle |
| CVE-2020-11261 / KGSL SVM range | Unresolved | Exact vendor patch delta or a bounded target-specific impact observation |
| CVE-2020-11239 / KGSL ION | Ruled out within reviewed transfer scope | Exact ABG366 match to the published 4.14/post-4.12 ION sequence |
| CVE-2018-5838 / OpenGL ES | Unresolved, low priority | Target-specific component and patch correspondence |
| CVE-2023-33107 / later display | Ruled out within reviewed target scope | ABG366 correspondence |
| BBB100-2 / BBB100-3 reports | Ruled out as proof for this target | Exact variant/build compatibility |

**Next action:** Preserve the UNRESOLVED classification. Continue only if a new exact-source lead or a newly justified, bounded, non-destructive question appears; do not repeat GOAL 011 or escalate to race, malformed-input, corruption, privilege, or root testing from current evidence.

## Objective

Determine whether temporary root access is technically feasible from the running Android environment on the owner's BlackBerry KEYone **BBB100-1**, without unlocking its bootloader or permanently altering firmware.

A successful report must refer to the **exact** model, build, kernel, security patch level, and authorized, reproducible verification evidence. Third-party results from different variants are not proof for this device.

## Verified progress

- Created the public project repository documentation.
- Owner-supplied and independently verified ADB evidence confirms **BBB100-1**, **ABG366**, Android **8.1.0 / API 27**, kernel **3.18.71-perf-ge4f181f** (built **2018-08-30**), and Android security patch **2018-09-01**. The target reports SELinux **Enforcing**, `uid=2000(shell)`, and flash-lock property **1**; the verified-boot-state property was empty (status unknown).
- Located two separate third-party reports **claiming** temporary root on **BBB100-2**, using distinct vulnerability families. No independent replication was performed by this project.
- Confirmed public vendor/Android bulletins for selected vulnerability identifiers.
- Identified a separate public **BBB100-3 / Android 7.1.1** research project reporting a GPU driver issue, not a root result for our target.
- Located the official BlackBerry MSM8953 source branch `msm8953/ABY299` at commit `a3ca3a86…`. It includes BBB100-1 board support, kernel 3.18.71, and KGSL, but no public `ABG366` branch was found.
- Static review of the ABY299 KGSL source found the code pattern described for CVE-2021-1905, and exact ABG366 KALLSYMS reconstruction/disassembly now confirms the corresponding pre-fix mapping-state sequence in the target image.
- Located two public records for an ABG366 KeyOne autoloader: HalabTech’s `bbry_qc8953_autoloader_user-common-ABG366` record and an independent AndroidFileHost `ABG366.7z` record with MD5 `15d995f8f836d7d1f8f8f7c3d37c8ed6`. They are firmware records, not kernel source.
- Downloaded the AndroidFileHost archive in an isolated temporary workspace and verified its published MD5. Its `boot.img` contains `build_number=ABG366`, `3.18.71-perf-ge4f181f`, and the exact 2018-08-30 kernel build timestamp; the embedded kernel configuration confirms KGSL/IOMMU and the relevant hardening options.
- Reconstructed the exact ARM64 kernel’s KALLSYMS table offline. The binary contains `kgsl_gpumem_vm_close` and `kgsl_iommu_set_svm_region`; disassembly confirms the pre-fix `useraddr` clearing pattern and the CVE-2020-11261-style endpoint checks. Reachability, exploitability, and temporary-root feasibility remain unverified.
- Extracted the exact ABG366 boot ramdisk SELinux policy and queried its compiled allow rules offline. `/dev/kgsl-3d0` is labeled `gpu_device`, and `untrusted_app`, `untrusted_app_25`, `priv_app`, `platform_app`, and `shell` each have `open`, `read`, `write`, `ioctl`, `map`, and related `chr_file` permissions to that type. This establishes a policy-level access boundary, not exploitability or root.
- Confirmed in the exact recovered ELF that `kgsl_ioctl_map_user_mem` and `kgsl_ioctl_gpuobj_import` are present, and that `kgsl_ioctl_map_user_mem_compat` calls the native map handler. This establishes compiled handler presence only; ioctl dispatch, accepted arguments, and exploitability remain unverified.
- Reconstructed the exact KGSL file-operations and generic ioctl table. `kgsl_fops` points to `kgsl_ioctl` and `kgsl_compat_ioctl`; `kgsl_ioctl_funcs` maps command `0xc0300915` to `kgsl_ioctl_map_user_mem` and `0xc0200948` to `kgsl_ioctl_gpuobj_import`. The route is statically connected, but runtime argument acceptance and exploitability remain unverified.
- Traced the exact `map_user_mem` path one level further: the handler conditionally calls `kgsl_setup_anon_useraddr`, which directly calls `kgsl_mmu_set_svm_region`; the MMU backend is selected through an operations pointer. This connects the registered ioctl to the confirmed SVM logic under the relevant memory-type/flag branch, without proving that a caller can satisfy those conditions or obtain a privilege primitive.
- Decoded the exact `kgsl_iommu_ops` table: its SVM operation entry points to `kgsl_iommu_set_svm_region`. This confirms the concrete IOMMU backend behind the indirect MMU dispatch in the ABG366 image; runtime initialization and caller-controlled conditions remain unverified.
- Confirmed the exact mapping lifecycle: `kgsl_mmap` assigns the `kgsl_gpumem_vm_ops` table to the VMA, and that table contains `kgsl_gpumem_vm_open`, `kgsl_gpumem_vm_close`, and `kgsl_gpumem_vm_fault`. The CVE-2021-1905-related close function is therefore connected to the mapped-VMA route in the exact image, while race and exploitability remain unverified.
- Recovered the shared-state sequence in the exact image: `get_mmap_entry` rejects a nonzero `entry->memdesc.useraddr` with `-EBUSY`, `kgsl_mmap` stores the entry in `vma->vm_private_data`, `vm_open` increments the entry reference, and `vm_close` clears the shared `useraddr` before dropping a reference. This confirms the pre-fix race-shaped state transition, but not a reproducible use-after-free or privilege escalation.
- Direct read-only ADB now confirms the target runtime exposes `/dev/kgsl-3d0` as `0666`, SELinux `gpu_device`, major `239` (`kgsl`), with the exact ABG366 identity and enforcing SELinux profile. F-024/F-025 add controlled shell-domain open/ioctl/map evidence; no exploit behavior was tested.
- The exact `map_user_mem` handler is now statically delimited into address/SVM and ION/DMA-BUF branches; the address branch is the relevant SVM route. This defines the scope of any future authorized behavior test without sending a request to the device.
- The exact anonymous-user-memory helper validates nonzero page-aligned size/offset and gates the SVM call on the CPU-map memory flag. This identifies the relevant static preconditions without constructing or sending a device request.
- After explicit authorization, a temporary self-written helper successfully opened `/dev/kgsl-3d0`, completed the benign `DEVICE_GETPROPERTY` ioctl, and closed the node as `shell`; cleanup was verified.
- After explicit authorization, one page-sized valid address/SVM `MAP_USER_MEM` request succeeded as `shell`; `munmap` and `close` succeeded, while the immediate `SHAREDMEM_FREE` returned `EINVAL`. The helper exited and was removed; no malformed input, repetition, concurrency, or race was attempted.
- Offline disassembly of the exact ABG366 image explains the `EINVAL` path: `SHAREDMEM_FREE` calls `kgsl_sharedmem_find`, which first rejects addresses failing `kgsl_mmu_gpuaddr_in_range`. The result is consistent with the returned SVM user address and does not prove a failed map or incomplete process cleanup.
- GOAL 003 Phase 2 established that a normal `untrusted_app` process (UID `10197`, domain `u:r:untrusted_app:s0:c512,c768`) can open `/dev/kgsl-3d0` and complete one valid page-sized address/SVM `MAP_USER_MEM` request; `munmap`/`close` and uninstall cleanup succeeded. No `SHAREDMEM_FREE`, lifecycle, race, malformed-input, exploit, or root test was performed.
- The authorized bounded range-gate follow-up repeated the valid map from `untrusted_app` and made one KGSL file `mmap` using its returned `gpuaddr`; it returned `EINVAL` before creating a device VMA. No VMA split, lifecycle race, malformed input, exploit, or root test was performed.
- GOAL 004 offline reconstruction confirms `get_mmap_entry` performs ID/address lookup, range, callback, shared-`useraddr`, and length gates before `kgsl_mmap` installs VMA state; the exact `vm_open`/`vm_close` callbacks retain the pre-fix shared-state/reference pattern. The app-domain `EINVAL` occurs before those callbacks.
- GOAL 005's matrix classifies CVE-2021-1905 and CVE-2020-11261 as target-specific static candidates with unresolved security impact; CVE-2020-11239 is not directly transferable, and the remaining leads lack exact-target proof. PAN, hardened usercopy, SELinux, IOMMU, Grsecurity, module signatures, and disabled user namespaces are confirmed mitigations, not exploitability verdicts.
- Rechecked the official repository refs and rejected an alleged separate KEYone kernel repository. No public `ABG366` source branch or verified `ge4f181f` commit was found; the negative result is recorded as a search result, not proof of nonexistence.
- Reviewed additional authoritative vulnerability records. ABY299 matches the published pre-fix SVM range-check pattern for CVE-2020-11261; CVE-2020-11239 is not directly transferable because its published analysis is tied to the 4.14/post-4.12 ION path. Both remain unverified for ABG366.
- Extracted additional provenance from the exact ABG366 kernel: internal Code Aurora/TCL MSM8953 source-path strings, KALLSYMS enabled, and global KGSL names. Public searches found no matching source snapshot; no function addresses were recoverable with the available host tools.

Details and sources: [findings](docs/findings.md).

## Blockers and unknowns

- **Exact vendor kernel source missing, exact kernel binary now available**: The public ABG366 boot artifact verifies the target kernel release/date and build number, but no public source tree or patch delta for that exact binary was verified. The local `blackberry-kernel.tar.gz` is a 9-byte `Not Found` placeholder, not a kernel archive.
- Verified Boot state is unknown because the queried property returned an empty value; do not interpret it as disabled.
- Whether another valid address-selection or VMA/lifecycle route can produce the relevant security impact. One valid map has succeeded from both `shell` and `untrusted_app`, while the returned-address device `mmap` was rejected by the range gate. No VMA lifecycle, concurrency, or race test has been performed. The shell-domain explicit free `EINVAL` is statically explained by the same range boundary.
- No authorized test or independently replicated temporary root result on the target.

## Next concrete action

**GOALS 006–018 reviewed**:

* Alternative routes were reviewed and excluded or prioritized by exact-target evidence.
* A bounded physical validation proposal was prepared but not executed.
* The consolidated assessment preserves the unresolved root status.
* An early GOAL 011 install attempt was prepared but stopped before launch because APK installation blocked; the corrected run later completed the permission-correct VMA test.
* GOAL 010's offline permission assessment is complete; no new physical operation was performed.
* GOAL 011 is `COMPLETE`: one ordinary-app allocation, device `mmap`, teardown, cleanup, and post-health check succeeded. This verifies normal VMA reachability only.
* STAGE A for GOALS 014–018 is complete and published in the roadmap; all five GOAL records are now `COMPLETE`.
* GOAL 014 verified local artifact provenance and exact-ELF inspection; only fresh kernel-to-ELF reconstruction is `BLOCKED` because `vmlinux-to-elf` is unavailable.
* GOALS 015–016 completed function-level patch audits: both CVE-2021-1905 fix themes are not observed, and the CVE-2020-11261 endpoint-check pattern remains present; runtime impact is unresolved.
* GOALS 017–018 completed an independent audit and consolidated decision; no conclusion supports exploitability or temporary root.
* GOAL 019 consolidated GOAL 011: one normal VMA lifecycle is verified, but individual callback execution and any lifetime failure are not independently proven.
* GOAL 020 assessed CVE-2021-1905 as an exact-image pre-fix-shaped candidate with unresolved security impact.
* GOAL 021 assessed CVE-2020-11261 as an exact-image endpoint-check candidate with unresolved security impact beyond normal behavior.
* GOAL 022 classified both candidates as unresolved and found no justification to repeat GOAL 011 or escalate to a race, malformed input, corruption, or privilege test.
* GOAL 023 searched authenticated public source refs and exact identifiers; no exact ABG366 source snapshot or vendor patch delta was verified.

## Evidence-based feasibility assessment

**Conclusion: UNRESOLVED for temporary root on the exact BBB100-1 ABG366 target.** No root result has been demonstrated, and the available evidence is not sufficient to claim either exploitability or impossibility.

- **Exact source:** Not found in the public search. The authenticated official `msm8953/ABY299` tree is the closest vendor-family baseline, not an ABG366 substitute. The exact ABG366 boot artifact and recovered ELF are the authoritative target-specific static evidence.
- **CVE-2021-1905 candidate:** The exact image contains the pre-fix `useraddr` state transition, the mapped-VMA callback table, the `mmap` assignment, the busy check, and the reference-count sequence. The route is connected in code, but scheduling, multiple-VMA behavior, memory lifetime, and any privilege primitive were not reproduced.
- **CVE-2020-11261 candidate:** The exact image contains the relevant SVM endpoint-check pattern, and the generic `IOCTL_KGSL_MAP_USER_MEM` route is statically connected through the IOMMU backend. A benign property ioctl and one valid page-sized address/SVM map succeed as `shell`; the relevant range condition and security impact remain unverified.
- **Privilege boundary:** The exact compiled SELinux policy permits basic character-device operations from standard app and shell domains for `gpu_device`; runtime probes confirm both shell and ordinary-app open/map behavior. Privilege impact and escalation remain untested.
- **Other candidates:** CVE-2018-5838 remains an advisory lead without target-specific binary proof. CVE-2020-11239 is not directly transferable from its analyzed 4.14/post-4.12 ION path. BBB100-2 and BBB100-3 reports remain different-build claims.

The minimum additional evidence to change this conclusion is either (a) an exact ABG366 source/patch-bearing snapshot that resolves vendor deltas, or (b) a newly justified, separately bounded observation of security-relevant lifecycle behavior. The normal VMA reachability test is complete and must not be repeated. A valid one-page map is verified from both `shell` and `untrusted_app`; the returned-address `mmap` and explicit free paths are rejected by the exact range gate, but no VMA race or privilege-impact test has been attempted.

## Completion criteria

Conclude with one of:

1. **Verified on target:** authorized, reproducible evidence demonstrates temporary root on the exact BBB100-1 build;
2. **Ruled out for a defined route:** adequate analysis or tests disprove a particular candidate on the exact build; or
3. **Unresolved:** a specific evidence-based feasibility assessment lists checked routes, uncertainties, and the minimum additional information required.

Do not conflate lack of proof with proof of impossibility. Never declare root achieved based only on another device's report.

## Boundaries

Development and documentation can proceed autonomously. Physical-device exploitation, aggressive fuzzing, partition changes, EDL/flashing, or bootloader changes require explicit approval. Public pushes must not disclose sensitive artifacts or unpublished actionable vulnerabilities.

## Next action
- Phase III GOALS 019–023 are `COMPLETE`. Preserve the unresolved classification and continue only if a new public source lead or a newly documented, independently bounded non-destructive question appears. Do not repeat GOAL 011 or begin race, malformed-input, corruption, privilege, or root testing from the current evidence.

