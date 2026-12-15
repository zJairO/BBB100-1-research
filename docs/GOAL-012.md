# GOAL 012 — KGSL feasibility decision

**Status:** COMPLETE — GOAL 011 completed the normal reachability condition; runtime security impact remains unresolved.

## Current evidence

The exact ABG366 image contains the KGSL allocation and VMA paths. An ordinary app has opened the node and completed one valid page-sized SVM map. GOAL 009 separately accepted one normal 4096-byte GPU allocation at `0x300000`, but its only writable mapping attempt used a read-only descriptor and stopped at generic `EACCES`. GOAL 011 later demonstrated one device VMA using the corrected descriptor mode.

## Interpretation after GOAL 011

GOAL 011 confirms that a normal unprivileged app can reach one ordinary ID-based KGSL VMA path and tear it down normally. The probe did not individually instrument `vm_open`, `vm_close`, or `vm_fault`, and it does not confirm CVE-2021-1905 exploitation, a use-after-free, memory corruption, arbitrary access, privilege escalation, or root. The remaining assumptions concern callback-level behavior beyond the aggregate result and any security impact under an untested lifecycle or schedule.

If GOAL 011 is authorized and fails at a driver boundary, classify that specific route only. Do not convert one allocation or one mapping failure into a general safety conclusion, and do not change parameters to force success. A failure before the driver remains a permission/ABI result; a driver error must be compared with the exact lookup, length, callback, and range gates already reconstructed.

Further offline analysis is useful only for exact source/patch correspondence; exploit development, race testing, and privilege testing are not justified by the present record.

## Decision

The KGSL line remains technically relevant, but the normal reachability test is complete. It is not justified to escalate from that test directly to a race or security-impact experiment. Temporary root remains unresolved.
