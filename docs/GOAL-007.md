# GOAL 007 — Controlled validation planning

**Status:** COMPLETE — proposal prepared; the bounded test was later covered by the standing owner authorization (2026-12-15) and completed as GOAL 011.

## Questions offline analysis cannot answer

Can a valid in-range KGSL allocation reach one ordinary VMA lifecycle on ABG366, and do the VMA callbacks preserve the expected reference and `useraddr` state? This is separate from any race or privilege-escalation test.

## Minimum proposal — requires new owner approval

**Activity:** one bounded, valid in-range KGSL allocation followed by one file-backed VMA mapping and ordinary cleanup from a disposable untrusted application.

**Purpose:** establish whether `get_mmap_entry`/`kgsl_mmap` and the normal VMA close path are reachable. Success would not demonstrate root or a vulnerability.

**Record:** syscall return codes, whether a VMA is created, process exit status, cleanup status, and post-test device/app health. Do not collect broad memory dumps or private identifiers.

**Stop:** kernel warning/oops, hang, disconnect, reboot, unexpected nonzero result, cross-process effect, or any need for malformed input, retries, concurrency, or a workaround for a rejected range.

**Cleanup:** terminate only the disposable process, remove its temporary package/artifacts, verify package/process absence, and check `/dev/kgsl-3d0`, SELinux mode, and ADB connectivity. Do not alter partitions, bootloader state, firmware, or persistent settings.

## Authorization gate

The proposal originally required separate owner approval. The standing owner authorization recorded on 2026-12-15 in `AGENTS.md` and `docs/decisions.md` later superseded that gate for controlled, non-destructive tests, and the permission-correct VMA test was completed as GOAL 011. Races, repeated allocation, VMA splitting, malformed ranges, use-after-free triggers, privilege escalation, fuzzing, and exploit payloads remain separately protected.
