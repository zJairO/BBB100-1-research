# GOAL 007 — Controlled validation planning

**Status:** COMPLETE — proposal prepared; physical execution remains `WAITING_FOR_APPROVAL`.

## Questions offline analysis cannot answer

Can a valid in-range KGSL allocation reach one ordinary VMA lifecycle on ABG366, and do the VMA callbacks preserve the expected reference and `useraddr` state? This is separate from any race or privilege-escalation test.

## Minimum proposal — requires new owner approval

**Activity:** one bounded, valid in-range KGSL allocation followed by one file-backed VMA mapping and ordinary cleanup from a disposable untrusted application.

**Purpose:** establish whether `get_mmap_entry`/`kgsl_mmap` and the normal VMA close path are reachable. Success would not demonstrate root or a vulnerability.

**Record:** syscall return codes, whether a VMA is created, process exit status, cleanup status, and post-test device/app health. Do not collect broad memory dumps or private identifiers.

**Stop:** kernel warning/oops, hang, disconnect, reboot, unexpected nonzero result, cross-process effect, or any need for malformed input, retries, concurrency, or a workaround for a rejected range.

**Cleanup:** terminate only the disposable process, remove its temporary package/artifacts, verify package/process absence, and check `/dev/kgsl-3d0`, SELinux mode, and ADB connectivity. Do not alter partitions, bootloader state, firmware, or persistent settings.

## Authorization gate

`WAITING_FOR_APPROVAL`: do not execute this proposal until the owner separately approves that exact activity and risks. Races, repeated allocation, VMA splitting, malformed ranges, use-after-free triggers, privilege escalation, fuzzing, and exploit payloads require separate approval.
