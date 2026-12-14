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

Steps 1–4 have been attempted. The ABY299 baseline is consistent with the pre-fix pattern, and KALLSYMS-aware reconstruction now confirms matching function-level patterns in the exact ABG366 Image. Reachability and exploitability remain outside what static code alone proves. See `docs/findings.md`, F-005, F-006, and F-008–F-014.
