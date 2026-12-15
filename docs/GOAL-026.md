# GOAL 026 — CVE-2020-11261 SVM range/overlap acceptance probe

**Status:** COMPLETE — distinct out-of-interval pages accepted; same-page re-map rejected with `ENOMEM`.

## Research question

Does the exact ABG366 `kgsl_iommu_set_svm_region` accept
`IOCTL_KGSL_MAP_USER_MEM` requests that re-map the same anonymous page
(overlapping SVM regions), consistent with the incomplete range/overlap
validation associated with CVE-2020-11261?

## Bounded operations

1. Disposable static probe run once as the ADB `shell` domain.
2. Open `/dev/kgsl-3d0` with `O_RDWR | O_CLOEXEC`.
3. Map two distinct 4096-byte anonymous pages.
4. Issue at most three `IOCTL_KGSL_MAP_USER_MEM` requests with
   `KGSL_USER_MEM_TYPE_ADDR` and `KGSL_MEMFLAGS_USE_CPU_MAP`: page1, page1
   again (overlap), and page2 (control).
5. Record return codes and returned GPU addresses; no other request and no
   loops.

## Risk, limits, and stop conditions

- Risk: medium — re-mapping the same page may expose a double-accounting path
  on teardown.
- Limits: one open, two pages, at most three map requests, no malformed input
  beyond the targeted overlap, no loops.
- Stop immediately on: oops/panic, reboot, hang, ADB disconnect, ANR, or any
  anomaly.

## Cleanup

`munmap` the two pages, `close`, remove the probe binary, and verify SELinux
`Enforcing`, `/dev/kgsl-3d0` presence, and boot state.

## Result — 2026-12-15

The probe ran once as `shell`: `open_rc=3`, pages at `0xf1636e000` and
`0xf1636d000`, `map1_rc=0` with `gpuaddr=0xf1636e000`, `map2_same_rc=-1` with
`errno=12 (ENOMEM)`, and `map3_other_rc=0` with `gpuaddr=0xf1636d000`.
Post-test health remained normal and the probe was removed.

Interpretation: distinct anonymous pages are accepted through the SVM route
even though their CPU addresses are far outside the reconstructed SVM interval,
consistent with the incomplete range/interval validation associated with
CVE-2020-11261. Re-mapping the same page is rejected with `ENOMEM`, so no
obvious same-page overlap primitive was observed. Security impact remains
unresolved and no privilege change was demonstrated.
