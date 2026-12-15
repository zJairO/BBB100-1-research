# GOAL 011 — Permission-correct VMA verification

**Status:** `WAITING_FOR_APPROVAL` — offline preparation complete; the previous physical-test authorization was consumed by GOAL 009.

## Offline preparation

GOAL 009 used a read-only descriptor (`O_CLOEXEC`) with `PROT_READ | PROT_WRITE` and `MAP_SHARED`. The related 3.18 `do_mmap_pgoff()` source returns `-EACCES` for that combination before calling the file's `mmap` operation. The exact ABG366 ELF has the connected KGSL allocation, lookup, unmapped-area, and `mmap` functions, so the normal driver path remains untested rather than disproven.

The only permitted correction is:

```c
openat(AT_FDCWD, "/dev/kgsl-3d0", O_RDWR | O_CLOEXEC, 0)
```

All other parameters remain unchanged: ordinary `untrusted_app` process, one 4096-byte `GPUMEM_ALLOC_ID` allocation without the CPU-map flag, the returned allocation ID as `id << PAGE_SHIFT`, the returned `mmapsize`, one `PROT_READ | PROT_WRITE`/`MAP_SHARED` mapping attempt, normal ID-based free, close, uninstall, and device-health verification. The Linux `mmap(2)` contract likewise states that requested protection must not conflict with the file's open mode: https://man7.org/linux/man-pages/man2/mmap.2.html.

## Physical execution gate

No application has been installed or launched for GOAL 011. A new explicit owner authorization is required for exactly one session. The authorization must not be interpreted to permit races, concurrency, VMA splitting, malformed input, changed allocation parameters, fuzzing, exploitation, privilege escalation, or root attempts.

## Expected outcomes

- A successful mapping would establish ordinary VMA-path reachability only.
- A driver-level `EINVAL`, `ERANGE`, `EBUSY`, or another documented error would identify a target-specific validation boundary and end the session.
- Any unexpected error, crash, hang, warning/oops, disconnect, reboot, cross-process effect, or need for a changed parameter/retry ends the session immediately.

In every outcome, collect only sanitized return statuses, whether a VMA was created, ordinary teardown status, process/package cleanup, and minimal device-health indicators. No broad memory inspection or private identifiers are permitted.

## Cleanup

Stop the disposable process if necessary, remove the application, verify package/process absence, confirm ADB connectivity, SELinux `Enforcing`, `/dev/kgsl-3d0` presence, boot health, and absence of relevant kernel/ANR indicators. Do not repair, reboot, reconfigure, or modify persistent device state.
