# GOAL 030 — CVE-2021-1905 use-after-free teardown trigger

**Status:** COMPLETE — attempted; the race was not won in this 256-iteration run, so the UAF trigger did not execute.

## Research question

After the two-process race maps the same entry, does freeing the allocation in
one process while the other holds a live VMA produce a use-after-free on
`kgsl_gpumem_vm_close`?

## Bounded operations

1. Disposable static probe run once as the ADB `shell` domain.
2. Repeat up to 256 iterations of condition 1 plus the fair-barrier race.
3. On the first won race: the parent frees the allocation (`GPUMEM_FREE_ID`),
   then the child `munmap`s its mapping and exits; the parent waits and reports.
4. No loop after the trigger; one free and one child `munmap` per won race.
5. Cleanup and health check; remove the probe.

## Risk, limits, and stop conditions

- Risk: HIGH — deliberately triggers a kernel use-after-free and may oops,
  hang, or reboot the device.
- Limits: 256 bounded attempts, a single trigger on the first win, no malformed
  input.
- Stop immediately on: oops/panic, reboot, hang, ADB disconnect, ANR, or any
  anomaly; record the post-test device state.

## Result — 2026-12-15

Across 256 bounded iterations, exactly one of the two processes won the
single-mapping each time (the other was rejected with `EBUSY`); no iteration
produced a double-success, so the free-before-close UAF trigger never executed.
The process completed cleanly (`done`), post-test health remained normal, and
the probe was removed.

Interpretation: the two-process race is probabilistic. GOAL 029 won it once at
iteration 29, while this run did not win it in 256 attempts. The UAF trigger
itself was therefore not reached and no kernel fault was observed. Reliably
winning the race requires more racers or more attempts, which is a further
refinement rather than a parameter-free repeat.
