# GOAL 001 — BBB100-1 Android-level temporary root research

**Status:** ACTIVE — initial public-source review completed (2026-12-09). **No root access has been demonstrated on the target BBB100-1.**

## Objective

Determine whether temporary root access is technically feasible from the running Android environment on the owner's BlackBerry KEYone **BBB100-1**, without unlocking its bootloader or permanently altering firmware.

A successful report must refer to the **exact** model, build, kernel, security patch level, and authorized, reproducible verification evidence. Third-party results from different variants are not proof for this device.

## Verified progress

- Created the public project repository documentation.
- Located two separate third-party reports **claiming** temporary root on **BBB100-2**, using distinct vulnerability families. No independent replication was performed by this project.
- Confirmed public vendor/Android bulletins for selected vulnerability identifiers.
- Identified a separate public **BBB100-3 / Android 7.1.1** research project reporting a GPU driver issue, not a root result for our target.

Details and sources: [findings](docs/findings.md).

## Blockers and unknowns

- Exact BBB100-1 Android build identifier and fingerprint.
- Running kernel build, Android security patch level, SELinux mode, and verified-boot state.
- Availability of a matching publicly auditable kernel source or signed stock firmware for static comparison.
- Whether any disclosed vulnerability is present, reachable, and relevant on this exact firmware.

## Next concrete action

When the physical device is available and the information is needed, perform only the **read-only ADB profile commands** documented in [device.md](docs/device.md). Sanitize the output before publishing. Then compare the results with the documented research profiles. No exploit execution is part of this step.

## Completion criteria

Conclude with one of:

1. **Verified on target:** authorized, reproducible evidence demonstrates temporary root on the exact BBB100-1 build;
2. **Ruled out for a defined route:** adequate analysis or tests disprove a particular candidate on the exact build; or
3. **Unresolved:** a specific evidence-based feasibility assessment lists checked routes, uncertainties, and the minimum additional information required.

Do not conflate lack of proof with proof of impossibility. Never declare root achieved based only on another device's report.

## Boundaries

Development and documentation can proceed autonomously. Physical-device exploitation, aggressive fuzzing, partition changes, EDL/flashing, or bootloader changes require explicit approval. Public pushes must not disclose sensitive artifacts or unpublished actionable vulnerabilities.
