# Roadmap — GOALS 014–018

**Status:** COMPLETE — STAGE A was published before execution; GOALS 014–018 are now assessed offline, with the GOAL 014 converter rerun explicitly `BLOCKED`.

## Dependency order

```text
GOAL 014 → GOAL 015 ─┐
          GOAL 016 ──┼→ GOAL 017 → GOAL 018
GOAL 011 remains an independent physical-validation gate.
```

All five goals begin as `PLANNED`. GOAL 011 remains `WAITING_FOR_APPROVAL`; this roadmap authorizes no physical operation. The exact ABG366 binary is authoritative, and ABY299 is only a related source.

| Goal | Question | Evidence required | Execution boundary | Deliverable |
| --- | --- | --- | --- | --- |
| 014 | Can the exact binary analysis be reproduced? | Local hashes, symbols, tools, provenance, and reproducibility limits. | Offline only; no raw firmware publication. | Artifact provenance record. |
| 015 | Which CVE-2021-1905 fixes are visible in ABG366? | Function-level comparison with authoritative patches and ABY299. | Offline only; no race or payload. | Patch-state matrix. |
| 016 | What is the exact CVE-2020-11261 patch state? | SVM interval logic compared with the published corrected behavior. | Offline only; no malformed range or bypass. | Exact patch-state assessment. |
| 017 | Do the important conclusions survive an independent audit? | Original evidence cross-check and corrected assumptions. | No repeated survey or new device test. | Independent evidence audit. |
| 018 | Is further temporary-root research justified? | Consolidated route classifications and minimum missing evidence. | No speculative exploit chain. | Feasibility decision. |

## Publication and checkpoint

This roadmap and the five `PLANNED` records are the required pre-execution checkpoint. The verified AI-PEF policy snapshot for this task is `3a3797cf086d273d3ea705c352a316a3b0f2eb1d`. After publication, execute 014, then 015/016, 017, and 018 in order. Preserve `kernel_aby299/` and `temp_kernel/`.
