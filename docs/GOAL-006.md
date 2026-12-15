# GOAL 006 — Alternative research routes

**Status:** COMPLETE — no additional route has target-specific evidence sufficient to displace the KGSL candidates.

## Assessment

| Route | Evidence and assessment | Priority |
| --- | --- | --- |
| CVE-2021-1905, KGSL VMA lifetime | Exact ABG366 pre-fix shared-state sequence and connected VMA callbacks; the app-domain returned-address `mmap` is rejected before VMA creation. Still unresolved. | Highest, only with separate approval. |
| CVE-2020-11261, KGSL SVM range | Exact endpoint-check pattern and successful one-page app map; the generic range gate rejects the returned address afterward. Security impact unresolved. | High, bounded validation only. |
| CVE-2020-11239, KGSL ION | Public analysis is for `coral-4.14` and the post-4.12 ION ABI; ABG366 is 3.18.71. Not transferable without an exact code match. | Low. |
| CVE-2018-5838, OpenGL ES | Official bulletin identifies a Qualcomm graphics EoP, but no affected component or fix delta was matched to ABG366. Advisory lead only. | Low. |
| CVE-2023-33107, Qualcomm display | The December 2023 bulletin records the issue, but it is much newer than ABG366 and no matching target code was found. | Exclude. |
| BBB100-2 / BBB100-3 reports | Different variants, builds, and Android/kernel baselines. Historical leads only. | Exclude. |

No additional route is supported strongly enough to justify payload development or active testing. The KGSL candidates remain the only routes with exact-binary code-pattern evidence and observed app reachability. No exploit source was copied or run.

Sources: [January 2021 bulletin](https://source.android.com/docs/security/bulletin/2021-01-01), [May 2021 bulletin](https://source.android.com/docs/security/bulletin/2021-05-01), [July 2018 bulletin](https://source.android.com/docs/security/bulletin/2018-07-01), [December 2023 bulletin](https://source.android.com/docs/security/bulletin/2023-12-01), [GHSL CVE-2020-11239 analysis](https://securitylab.github.com/advisories/GHSL-2020-375-kgsl/).
