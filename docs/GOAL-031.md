# GOAL 031 — CVE-2021-1905 multi-racer UAF trigger

**Status:** COMPLETE — multi-racer race won at iteration 86 (two winners); the free-before-close trigger executed with no immediate kernel fault.

## Research question

With more racers sharing the GPU address space, can at least two processes win
the mapping race reliably enough to free `kgsl_mem_entry` while a stale VMA is
still alive, and does the stale-VMA teardown produce an observable kernel fault?

## Bounded operations

1. Disposable static probe run once as the ADB `shell` domain.
2. Up to 256 iterations: condition 1 (three-page allocation, split, close one
   VMA), then four racers (parent plus three children) all `mmap` the full
   allocation after a shared barrier.
3. On the first iteration with at least two winners: the parent frees the
   allocation and unmaps while the children delay their `munmap`, then the
   children unmap and exit.
4. Stop on the first trigger or any anomaly; cleanup and health check.

## Risk, limits, and stop conditions

- Risk: HIGH — a multi-process use-after-free can oops, hang, or reboot.
- Limits: 256 bounded iterations, four racers, a single trigger.
- Stop immediately on: oops/panic, reboot, hang, ADB disconnect, ANR, or any
  anomaly.

## Result — 2026-12-15

At iteration 86 the race produced two winners (parent and child 3 mapped the
same entry). The trigger then ran: `GPUMEM_FREE_ID` returned 0, the parent
unmapped its VMAs, and the children (after their delay) unmapped and exited.
The probe completed (`done`) with no crash, hang, or reboot; post-test health
was normal (boot complete, SELinux `Enforcing`, `/dev/kgsl-3d0` present, device
uptime unchanged at about 11 days).

Interpretation: the free-before-close sequence executed with two concurrent
winners but produced no observable kernel fault. The entry was either not
freed while a stale VMA was touched in this order, or the resulting
use-after-free was silent. The CVE-2021-1905 trigger is reproduced, but the
fault-to-primitive step remains unobserved.
