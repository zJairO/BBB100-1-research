# GOAL 009 — Controlled KGSL VMA lifecycle validation

**Status:** COMPLETE — allocation succeeded in-range; the single VMA attempt was rejected at a file-permission boundary, so driver VMA creation remains unverified.

## Pre-test review

The repository, GOALS 003–008, exact ABG366 ELF assessment, and GOAL 007 proposal were reviewed before device interaction. The working tree retained the pre-existing untracked `kernel_aby299/` and `temp_kernel/` directories. GOAL 008 was complete and temporary root remained unresolved.

The verified AI-PEF policy snapshot used for this session was `3a3797cf086d273d3ea705c352a316a3b0f2eb1d`. The target was selected explicitly by its local ADB serial; the unrelated connected emulator was not used or modified.

## Offline test design

The related ABY299 UAPI defines `IOCTL_KGSL_GPUMEM_ALLOC_ID` (`0xc0300934`) with a 4096-byte request, returning an allocation ID, GPU address, and `mmapsize`. With `KGSL_MEMFLAGS_USE_CPU_MAP` absent, this is the normal GPU-address allocation path rather than the previously rejected SVM CPU-VA path. The exact ABG366 ELF contains `kgsl_ioctl_gpumem_alloc_id`, `kgsl_ioctl_gpumem_free_id`, and the KGSL ioctl table. The documented ID-based file mapping uses the returned ID as the page offset (`id << PAGE_SHIFT`), and normal cleanup uses `GPUMEM_FREE_ID`.

This route is supported by the available evidence and does not manipulate a rejected address, use malformed input, or depend on a race. The diagnostic used one 4096-byte allocation, one mapping attempt, and ordinary cleanup only.

## Device preflight

The intended physical device reported:

- model `BBB100-1`;
- build `ABG366`;
- Android `8.1.0`, API 27;
- kernel `3.18.71-perf-ge4f181f`, built 2018-08-30;
- security patch `2018-09-01`;
- SELinux `Enforcing`;
- `/dev/kgsl-3d0` present as `239,0`, mode `0666`, context `u:object_r:gpu_device:s0`.

The baseline had `sys.boot_completed=1`, no reported ANR count, and working ADB. No root, bootloader, partition, firmware, or persistent configuration operation was performed.

## Disposable application and single test

A minimal native diagnostic APK ran inside the actual application process with no permissions, system signature, helper process, persistence, race logic, retries, or exploit logic. The process reported UID `10199` and domain `u:r:untrusted_app_25:s0:c512,c768`.

Observed sanitized result:

| Operation | Result |
| --- | --- |
| KGSL open | succeeded |
| `GPUMEM_ALLOC_ID`, 4096 bytes | succeeded (`alloc_rc=0`) |
| returned allocation | `id=1`, `gpuaddr=0x300000`, `mmapsize=4096` |
| one file-backed `mmap` attempt | failed with `EACCES` (`errno=13`) |
| device VMA teardown | not applicable; no mapping was created |
| `GPUMEM_FREE_ID` | succeeded (`free_id_rc=0`) |
| descriptor close | succeeded (`close_rc=0`) |

The returned `0x300000` lies in the exact compatible interval `[0x300000, 0xbf000000)`. The test application opened the descriptor without write access while requesting a writable mapping; therefore the `EACCES` result is consistent with a generic file-permission boundary and does not prove that the KGSL `get_mmap_entry`/`kgsl_mmap` path ran. The exact cause was not independently instrumented, and no second attempt is permitted under this authorization.

## Cleanup and health verification

The diagnostic application was force-stopped and uninstalled. Package and process absence were verified. The device remained connected, `Enforcing`, boot-complete, and responsive; `/dev/kgsl-3d0` remained present with the same `gpu_device` label and mode. No reboot, hang, kernel warning, ANR, cross-process effect, or persistent change was observed.

## Assessment

- **Valid in-range allocation:** confirmed.
- **Normal KGSL VMA creation:** not established; the only attempt returned `EACCES` before a device VMA could be shown.
- **Ordinary VMA teardown:** not applicable because no VMA was created.
- **CVE-2021-1905:** lifecycle behavior remains unresolved; no callback or race was exercised.
- **CVE-2020-11261:** this result does not change the prior assessment; no malformed range or SVM operation was used.
- **Temporary root:** not demonstrated; no `uid=0` or privilege change occurred.

**Classification:** inconclusive due to a specific technical limitation in the single approved attempt. A permission-correct rerun would require new owner authorization; it cannot be inferred from this one-session approval.
