# ABG366 kernel-source investigation

This note records the source-discovery result for the exact BBB100-1 target. It does not treat the kernel suffix `ge4f181f` as a public Git commit.

## Target

- Device: BlackBerry KEYone BBB100-1
- Build: ABG366
- Android: 8.1.0 / API 27
- Kernel: `3.18.71-perf-ge4f181f`, built 2018-08-30
- Security patch: 2018-09-01

## Results

The official [BlackBerry Android kernel repository](https://github.com/blackberry/android-linux-kernel) exposes an MSM8953 branch named [`msm8953/ABY299`](https://github.com/blackberry/android-linux-kernel/tree/msm8953/ABY299), at commit [`a3ca3a86bcbb541083c47743cd26dd2be15f23e8`](https://github.com/blackberry/android-linux-kernel/commit/a3ca3a86bcbb541083c47743cd26dd2be15f23e8). It contains BBB100 device support, Linux 3.18.71, and Qualcomm KGSL code.

An authenticated `git ls-remote --heads --tags` check of that official repository returned no `ABG366` or other MSM8953 branch matching the target. The proposed repository `blackberry/blackberry-keyone-kernel` does not exist publicly (HTTP 404 / Git repository not found). The historical repository issue [“No sources for KEYone/Motion/Aurora”](https://github.com/blackberry/android-linux-kernel/issues/4) records the absence of those sources as a concern, but is not proof that no later source archive exists.

The string `ge4f181f` is present in the target kernel’s Linux version string, but no verified AOSP or BlackBerry commit with that identifier was found. The exact ABG366 source and vendor patch delta therefore remain unavailable.

## Transfer limits

ABY299 is a related vendor-family baseline only. Its KGSL source can identify relevant code paths, but it cannot establish the contents or exploitability of ABG366. The exact ABG366 boot image and embedded configuration are documented in `docs/findings.md` findings F-008 through F-010.
