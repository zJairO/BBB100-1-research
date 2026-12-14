# Decisions

| Date | Decision | Reason |
| --- | --- | --- |
| 2026-12-09 | Use this repository exclusively for BBB100-1 security research. Keep Rust Shell development separate. | Avoid mixed scope and misleading project results. |
| 2026-12-09 | Commit validated, non-sensitive work directly to `main`; do not create `dev`. | One active branch is sufficient for this project. |
| 2026-12-09 | Use English for repository content and Git history. | Consistency and public readability. |
| 2026-12-09 | Require explicit approval for physical-device exploitation, destructive testing, EDL/flashing, and bootloader changes. | Avoid unintended device damage or loss. |
| 2026-12-09 | Keep private identifiers, sensitive firmware artifacts, and unreviewed exploit details outside public Git history. | The repository is public. |
| 2026-12-09 | Treat root claims on BBB100-2 and BBB100-3 as leads, not BBB100-1 proof. | Exact firmware compatibility has not been checked. |
| 2026-12-14 | Treat official `msm8953/ABY299` as the closest vendor comparison source, not an ABG366 substitute. | It matches BlackBerry BBB100/MSM8953 and kernel 3.18.71, but its build label and patch delta differ from ABG366. |
| 2026-12-14 | Record the CVE-2021-1905 KGSL pattern as plausible in ABY299 and unknown in ABG366. | The related source shows the pre-fix mapping-state pattern, while exact target source and binary equivalence are unavailable. |
| 2026-12-14 | Use AI-PEF snapshot `22dc1a1f0d4dab7269c5d82c0881b07c31ba4019` as the verified task-start policy evidence. | The authenticated `zJairO/AI-PEF:main` reference was resolved before repository work and read from that same snapshot. |
| 2026-12-14 | Treat public ABG366 autoloader records as firmware leads, not source or patch evidence. | AndroidFileHost supplies an uploader, date, size, and MD5, but neither it nor HalabTech exposes source or kernel contents; the tested HalabTech download endpoint returned HTTP 403/Cloudflare challenge. |
| 2026-12-14 | Promote the AndroidFileHost ABG366 archive from a lead to verified binary evidence, while retaining source uncertainty. | The downloaded archive matched its published MD5; `boot.img` contains ABG366, the exact reported kernel release/date, and an embedded configuration. |
| 2026-12-14 | Do not assign a CVE-2021-1905 binary verdict to ABG366. | Offline inspection found relevant KGSL strings but no recoverable function symbols or verified load address; exact source/patch evidence is still required. |
| 2026-12-14 | Remove unsupported source/CVE claims from auxiliary analysis notes. | The claimed `blackberry-keyone-kernel` repository and `ge4f181f` source commit were not verified, and placeholder CVE identifiers violated the project’s evidence rules. |
| 2026-12-14 | Track CVE-2020-11261 as a second plausible ABY299 KGSL pattern, while keeping ABG366 unknown. | The related source contains the documented SVM endpoint checks, but the exact ABG366 implementation and device exposure remain unavailable. |
| 2026-12-14 | Treat ABG366’s embedded Code Aurora/TCL source path as provenance metadata only. | The string identifies an internal build line but produced no public source match or commit; it cannot substitute for exact vendor source. |
| 2026-12-14 | Upgrade the ABG366 KGSL assessment from source-family plausibility to exact code-pattern confirmation. | KALLSYMS reconstruction and offline AArch64 disassembly recovered `kgsl_gpumem_vm_close` and `kgsl_iommu_set_svm_region`; the result still does not prove exploitability or root. |
| 2026-12-14 | Record the ABG366 SELinux KGSL boundary as policy-permitted, not runtime-proven. | The exact boot ramdisk policy labels `/dev/kgsl-3d0` as `gpu_device` and grants the relevant character-device operations to the app/shell domains queried with SETools; no device node, ioctl behavior, or exploitability was tested. |
| 2026-12-14 | Record compiled KGSL ioctl-handler presence separately from runtime dispatch. | Exact-ELF symbols and disassembly show the native map-user-memory and GPU-object-import handlers plus the compat wrapper, but no ioctl was issued and no dispatch or argument-validation behavior was tested. |
| 2026-12-14 | Upgrade exact ABG366 KGSL reachability to statically connected ioctl dispatch, while retaining runtime uncertainty. | Recovered `kgsl_fops`, `kgsl_ioctl`, and the decoded `kgsl_ioctl_funcs` entries connect the relevant handlers to command numbers; no device-node, argument-validation, race, or exploit behavior was tested. |
