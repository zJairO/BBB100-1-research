# GOAL 013 — Research direction and root feasibility

**Status:** COMPLETE — no new route currently has stronger evidence than the bounded KGSL validation path.

## Route decision

| Candidate | Current classification | Minimum missing evidence | Direction |
| --- | --- | --- | --- |
| CVE-2021-1905 / KGSL VMA lifetime | **Unresolved** | One permission-correct ordinary VMA lifecycle, then separately approved security-impact evidence if warranted. | Keep at GOAL 011 gate. |
| CVE-2020-11261 / KGSL SVM range | **Unresolved** | Exact source/patch delta or a separately approved target-specific security-impact observation. | Do not infer impact from the normal GPU allocation test. |
| CVE-2020-11239 / KGSL ION | **Ruled out within reviewed transfer scope** | An exact ABG366 match to the published 4.14/post-4.12 ION sequence. | No further priority without new code evidence. |
| CVE-2018-5838 / OpenGL ES | **Unresolved, low priority** | A target-specific affected component and patch correspondence. | Do not test without new evidence. |
| CVE-2023-33107 / later Qualcomm display | **Ruled out within reviewed target scope** | ABG366 correspondence, which has not been found. | Exclude. |
| BBB100-2/BBB100-3 reports | **Ruled out as proof for BBB100-1** | Exact variant/build compatibility. | Historical context only. |

## New public evidence and limits

The public Linux `mmap(2)` contract confirms that requested protection must agree with the file's open mode. This supports the GOAL 010 explanation of GOAL 009's `EACCES`, but it is generic operating-system evidence, not proof of KGSL vulnerability or exploitability: https://man7.org/linux/man-pages/man2/mmap.2.html.

No genuinely new public vulnerability record was found that is more target-specific than the already reviewed advisories. The exact ABG366 binary, runtime app reachability, allocation result, and related ABY299 source remain the strongest evidence. Different builds and later advisories remain insufficient substitutes.

## Recommendation

Do not switch to a speculative vulnerability chain. Keep the project at the single permission-correct VMA reachability gate, pending explicit owner authorization. If that authorization is not granted, retain the current unresolved assessment and continue only exact-source or patch-delta research. Temporary root has not been demonstrated and feasibility has not materially changed.
