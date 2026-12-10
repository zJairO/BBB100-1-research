# GOAL 001 — BBB100-1 Android-level temporary root research

**Status:** ACTIVE — owner-supplied read-only ADB profile reviewed (2026-12-09). **No root access has been demonstrated on the target BBB100-1.**

## Objective

Determine whether temporary root access is technically feasible from the running Android environment on the owner's BlackBerry KEYone **BBB100-1**, without unlocking its bootloader or permanently altering firmware.

A successful report must refer to the **exact** model, build, kernel, security patch level, and authorized, reproducible verification evidence. Third-party results from different variants are not proof for this device.

## Verified progress

- Created the public project repository documentation.
- Owner-supplied ADB transcript confirms **BBB100-1**, **ABG366**, Android **8.1.0 / API 27**, kernel **3.18.71-perf-ge4f181f** (built **2018-08-30**), and Android security patch **2018-09-01**. The reported ADB session had SELinux **Enforcing** and `uid=2000(shell)`; the reported flash lock property was **1**. The verified-boot-state property was empty (status unknown). This project has **not independently run ADB**.
- Located two separate third-party reports **claiming** temporary root on **BBB100-2**, using distinct vulnerability families. No independent replication was performed by this project.
- Confirmed public vendor/Android bulletins for selected vulnerability identifiers.
- Identified a separate public **BBB100-3 / Android 7.1.1** research project reporting a GPU driver issue, not a root result for our target.

Details and sources: [findings](docs/findings.md).

## Blockers and unknowns

- **Vendor kernel source missing**: No public repository or archive for kernel **3.18.71‑perf‑ge4f181f** / build **ABG366** is currently available in the repository. The `blackberry-kernel.tar.gz` placeholder is empty.
- Verified Boot state is unknown because the queried property returned an empty value; do not interpret it as disabled.
- Whether disclosed vulnerability fixes or affected code paths exist in this exact vendor kernel and driver.
- No authorized test or independently replicated temporary root result on the target.

## Next concrete action

**Locate a vendor-provided kernel source tree for the exact build**:

* Target: Android 8.1.0, build **ABG366**, kernel **3.18.71‑perf‑ge4f181f** (built 2018‑08‑30).
* Search publicly available repositories or vendor download portals for a tarball or git archive matching the kernel version and build ID.
* Once obtained, perform a static comparison of the `drivers/gpu/qualcomm` KGSL driver and other relevant modules against the security advisories listed in `docs/findings.md`.
* No device interaction or code execution is required for this step.

## Completion criteria

Conclude with one of:

1. **Verified on target:** authorized, reproducible evidence demonstrates temporary root on the exact BBB100-1 build;
2. **Ruled out for a defined route:** adequate analysis or tests disprove a particular candidate on the exact build; or
3. **Unresolved:** a specific evidence-based feasibility assessment lists checked routes, uncertainties, and the minimum additional information required.

Do not conflate lack of proof with proof of impossibility. Never declare root achieved based only on another device's report.

## Boundaries

Development and documentation can proceed autonomously. Physical-device exploitation, aggressive fuzzing, partition changes, EDL/flashing, or bootloader changes require explicit approval. Public pushes must not disclose sensitive artifacts or unpublished actionable vulnerabilities.

## Next action
- Perform a detailed static analysis of the vendor kernel’s KGSL driver to confirm whether all backported patches are present and fully applied.

