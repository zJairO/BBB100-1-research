# GOAL 011 — Permission-correct VMA verification

**Status:** `ABORTED / INCONCLUSIVE` — the disposable APK build was verified, but installation blocked before the application launched. No KGSL operation or VMA attempt ran.

## Offline preparation

GOAL 009 used a read-only descriptor (`O_CLOEXEC`) with `PROT_READ | PROT_WRITE` and `MAP_SHARED`. The related 3.18 `do_mmap_pgoff()` source returns `-EACCES` for that combination before calling the file's `mmap` operation. The exact ABG366 ELF has the connected KGSL allocation, lookup, unmapped-area, and `mmap` functions, so the normal driver path remains untested rather than disproven.

The only permitted correction is:

```c
openat(AT_FDCWD, "/dev/kgsl-3d0", O_RDWR | O_CLOEXEC, 0)
```

All other parameters remain unchanged: ordinary `untrusted_app` process, one 4096-byte `GPUMEM_ALLOC_ID` allocation without the CPU-map flag, the returned allocation ID as `id << PAGE_SHIFT`, the returned `mmapsize`, one `PROT_READ | PROT_WRITE`/`MAP_SHARED` mapping attempt, normal ID-based free, close, uninstall, and device-health verification. The Linux `mmap(2)` contract likewise states that requested protection must not conflict with the file's open mode: https://man7.org/linux/man-pages/man2/mmap.2.html.

## Physical execution authorization

The owner's standing authorization, recorded in `AGENTS.md` and `docs/decisions.md` on 2026-12-15, covered this **single permission-correct VMA test** on the owned BBB100-1 / ABG366. No per-test permission request was required. The test was attempted once on 2026-12-15; the installer blocked before launch and the operation was aborted.

Before running, verify the actual device identity, read the standing test policy, check an appropriate backup/recovery plan, record the bounded test plan and stop conditions, then use only the single previously proposed operation. Do not infer authorization for parameter changes, retries after an unexpected result, stress loops, uncontrolled race/fuzz operations, persistence or destructive changes. Log the result and post-test device health, including negative and aborted results.

## Expected outcomes

- A successful mapping would establish ordinary VMA-path reachability only.
- A driver-level `EINVAL`, `ERANGE`, `EBUSY`, or another documented error would identify a target-specific validation boundary and end the session.
- Any unexpected error, crash, hang, warning/oops, disconnect, reboot, cross-process effect, or need for a changed parameter/retry ends the session immediately.

In every outcome, collect only sanitized return statuses, whether a VMA was created, ordinary teardown status, process/package cleanup, and minimal device-health indicators. No broad memory inspection or private identifiers are permitted.

## Execution record — 2026-12-15

- **Authorization and bounds:** Used the standing owner authorization in `AGENTS.md`, with the exact ABG366 target selected by its ADB serial. The only intended device operation was one install, one launch, one 4096-byte allocation, one `O_RDWR | O_CLOEXEC` open, one writable shared `mmap` using the returned allocation ID offset, normal teardown, and immediate cleanup. No loop, retry, race, malformed input, privilege change, or persistence operation was authorized or attempted.
- **Preflight:** ADB reported the intended BBB100-1 only; model/build/kernel matched the documented target, SELinux was `Enforcing`, boot completion was `1`, and `/dev/kgsl-3d0` was present with `gpu_device` context and mode `0666`. The package was absent.
- **Build:** The self-written disposable APK passed `apksigner verify` with v2/v3 signatures. A local packaging error was corrected before any device action.
- **Observed stop condition:** The first `adb install` did not return after approximately 90 seconds and was interrupted. After offline/read-only ADB diagnostics confirmed no pending package session, a second identical install attempt was made with a 45-second bound; it exited with timeout status `124`. The activity was never launched, no process was created, and no allocation, `mmap`, free, or close ioctl was issued. No further retry or parameter change was made.
- **Cleanup and health:** Package/process absence was verified. The device remained connected, boot-complete, SELinux `Enforcing`, with `/dev/kgsl-3d0` present; uptime advanced normally and the bounded kernel-log check showed no panic, oops, BUG, fatal, watchdog, or GPU/KGSL indicator.
- **Classification:** **Inconclusive for VMA reachability.** Two bounded identical installer attempts identify an unresolved ADB/package-installation blocker, not a KGSL rejection and not evidence for or against CVE-2021-1905, privilege escalation, or temporary root.
- **Remaining uncertainty:** The permission-correct VMA path remains untested. Any future attempt must first diagnose the installation transport issue offline or with ordinary read-only ADB diagnostics; it must not silently retry the physical probe or alter its parameters.

## Follow-up launch record — 2026-12-15

- The APK eventually installed successfully after the bounded installer timeout, but its first launch terminated immediately with `UnsatisfiedLinkError` because the native library was packaged at the wrong APK path. No native probe code ran and no KGSL request was issued.
- A corrected APK was built and locally verified with the library at `lib/arm64-v8a/libgoal011probe.so`. It has not yet been installed or launched.

## Cleanup

Stop the disposable process if necessary, remove the application, verify package/process absence, confirm ADB connectivity, SELinux `Enforcing`, `/dev/kgsl-3d0` presence, boot health, and absence of relevant kernel/ANR indicators. Do not repair, reboot, reconfigure, or modify persistent device state.
