# GOAL 021 — CVE-2020-11261 SVM assessment

**Status:** `PLANNED`

## Technical question

What does the exact ABG366 SVM validation path establish about CVE-2020-11261,
and is there evidence of a security consequence beyond an inconsistent range
check?

## Existing evidence

- Exact ABG366 `kgsl_iommu_set_svm_region` reconstruction and endpoint checks.
- GOAL 016 comparison with the GHSL advisory and its clarification.
- One valid ordinary-app address/SVM map and the separately explained generic
  lookup/range rejection of the returned address in prior bounded probes.

## Dependencies

GOAL 019, GOAL 016, GOAL 017, and the exact-image records in
`docs/findings.md`.

## Permitted work and evidence method

Offline comparison with authoritative Android/Qualcomm and GHSL records,
related ABY299 source, exact disassembly, and existing sanitized runtime
observations. Identify mitigations, implementation assumptions, and
runtime-dependent uncertainties without attempting to bypass validation.

## Prohibited operations and stop conditions

Do not create malformed ranges, overlapping mappings, integer-wrap inputs,
validation bypasses, arbitrary-memory operations, races, corruption, or
privilege tests. Stop if a proposed claim depends on an unobserved page-table
state or an unverified vendor patch delta.

## Completion criteria

- The exact endpoint-check behavior is stated with its evidence boundary.
- The GHSL clarification and relevant mitigations are incorporated.
- Any security consequence beyond the inconsistent check is classified as
  verified, ruled out only within a defined scope, or unresolved.
- No exploitability or root claim is made.

## Expected deliverable

An evidence-based target-specific SVM assessment and a precise list of missing
evidence.
