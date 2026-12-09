# Decisions

| Date | Decision | Reason |
| --- | --- | --- |
| 2026-12-09 | Use this repository exclusively for BBB100-1 security research. Keep Rust Shell development separate. | Avoid mixed scope and misleading project results. |
| 2026-12-09 | Commit validated, non-sensitive work directly to `main`; do not create `dev`. | One active branch is sufficient for this project. |
| 2026-12-09 | Use English for repository content and Git history. | Consistency and public readability. |
| 2026-12-09 | Require explicit approval for physical-device exploitation, destructive testing, EDL/flashing, and bootloader changes. | Avoid unintended device damage or loss. |
| 2026-12-09 | Keep private identifiers, sensitive firmware artifacts, and unreviewed exploit details outside public Git history. | The repository is public. |
| 2026-12-09 | Treat root claims on BBB100-2 and BBB100-3 as leads, not BBB100-1 proof. | Exact firmware compatibility has not been checked. |
