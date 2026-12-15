# GOAL 010 — KGSL VMA permission verification

**Status:** COMPLETE — offline limitation explained and the permission-correct validation proposal prepared; it was later executed under the standing owner authorization (2026-12-15) as GOAL 011.

## Offline verification

The GOAL 009 native diagnostic opened `/dev/kgsl-3d0` with only `O_CLOEXEC`, so its descriptor was read-only. It then requested `PROT_READ | PROT_WRITE` with `MAP_SHARED` using the returned allocation ID offset.

The related 3.18 kernel source's generic `do_mmap_pgoff()` checks `MAP_SHARED` plus `PROT_WRITE` against `file->f_mode & FMODE_WRITE` and returns `-EACCES` before checking or calling `file->f_op->mmap` (`kernel_aby299/mm/mmap.c:1490-1525`). Therefore the observed `errno=13` is strongly explained as the standard Linux file-permission check, not a KGSL range, entry, VMA, or callback result.

The exact ABG366 ELF contains the connected `get_mmap_entry`, `kgsl_get_unmapped_area`, and `kgsl_mmap` functions. The related KGSL source shows that, after the generic check, the ID offset is resolved by `get_mmap_entry`; the entry's callbacks and length are validated, and `kgsl_mmap` installs the VMA private state. GOAL 009 did not reach that driver-specific stage because its descriptor lacked write access.

This conclusion uses the exact diagnostic flags, matching 3.18 source, observed `EACCES`, and exact-target connected symbols. The exact ABG366 `do_mmap_pgoff` body was not independently disassembled in this goal, so the precise call-stack boundary remains a source-and-errno inference rather than a runtime trace.

## Permission requirements

The correction is only to open the same node with `O_RDWR | O_CLOEXEC`. It does not require a permission, SELinux, signature, system-app, root, or helper-process change. The observed ABG366 policy already permits the ordinary app's basic KGSL character-device operations.

The allocation remains one 4096-byte `GPUMEM_ALLOC_ID` request with no CPU-map flag, using the returned ID and `mmapsize`. The mapping remains one `PROT_READ | PROT_WRITE`, `MAP_SHARED` operation at `id << PAGE_SHIFT`. No address, size, flag, offset, retry, or validation boundary is changed.

## Bounded validation proposal — authorization gate

The proposal originally required separate explicit owner authorization. It was subsequently covered by the standing owner authorization recorded on 2026-12-15 and executed once as GOAL 011, which completed the permission-correct VMA path. No further rerun is authorized.

1. Run a disposable ordinary `untrusted_app` diagnostic and verify its UID/domain.
2. Open `/dev/kgsl-3d0` with `O_RDWR | O_CLOEXEC`.
3. Issue exactly one 4096-byte `GPUMEM_ALLOC_ID` request with the validated flags.
4. Issue exactly one `mmap` using the returned allocation ID page offset and `mmapsize`.
5. If successful, record mapping success and perform ordinary `munmap`.
6. Free the allocation by ID, close the descriptor, uninstall the app, and verify device health.

A successful mapping would establish normal VMA-path reachability only; it would not establish CVE-2021-1905 impact, memory corruption, privilege escalation, or root.

## Risks and stop conditions

Stop on any kernel warning/oops, process crash or hang, ADB disconnect, reboot, unexpected cross-process effect, nonzero result requiring a changed parameter, or any need for repetition, malformed input, VMA manipulation, concurrency, or workaround. Do not inspect broad memory, alter SELinux or permissions, or attempt recovery beyond ordinary cleanup.

Cleanup is limited to the disposable process/application and its allocation. Verify package/process absence, ADB connectivity, SELinux `Enforcing`, `/dev/kgsl-3d0` presence, boot health, and absence of relevant kernel/ANR indicators. No physical operation is authorized by GOAL 010 itself.

## Current conclusion

GOAL 009's allocation result remains valid and in-range. Its `EACCES` does not rule out the KGSL VMA route because the request was rejected by the generic permission gate first. The normal VMA lifecycle remains **unverified**, and temporary root remains **UNRESOLVED**.
