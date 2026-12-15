# Static KGSL analysis plan

## Objective

Determine, using public source and offline artifacts only, whether the exact ABG366 kernel contains the code pattern associated with CVE-2021-1905 or the relevant fixes. Do not infer exploitability from a related kernel.

## Method

1. Preserve the exact ABG366 boot and decompressed-kernel hashes outside the public repository.
2. Inspect the official BlackBerry `msm8953/ABY299` KGSL baseline and record relevant functions and structures.
3. Compare those paths with the public Android/Qualcomm patch descriptions and diffs.
4. Attempt binary-level comparison only when symbols, relocation information, or a verified load address make the result reproducible.
5. Record exact-source gaps and avoid copying exploit code or publishing actionable details.

## Current result

Steps 1–4 have been attempted. The ABY299 baseline is consistent with the pre-fix pattern, and KALLSYMS-aware reconstruction plus ELF data/call-chain analysis confirms the matching function-level patterns and connected ioctl/VMA routes in the exact ABG366 image. Static policy and read-only ADB now confirm the relevant `gpu_device` policy and `/dev/kgsl-3d0` node exposure; controlled shell-domain probes also confirm one benign property ioctl and one valid page-sized `MAP_USER_MEM` request. Ordinary-app reachability, scheduling, allocation behavior, exploitability, and root impact remain unproven. See `docs/findings.md`, F-005, F-006, and F-008–F-026.
