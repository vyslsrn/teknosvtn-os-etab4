# Development chronology and observed changes

| Period (2026) | Recorded work and evidence scope |
|---|---|
| December 8–9 | v004 offline LineageOS/kernel compatibility work and archived pinned source revisions. Offline acceptance did not establish hardware acceptance. |
| December 10–11 | Windows/native Linux legacy Fastboot RAM transfers failed. These diagnostic failures did not prove a unique root cause. Later A11.1 installation is established by separate later records; no transport success is inferred from the earlier tests. |
| December 12–14 | A4 gralloc buffer-import shim, A7 power/regulator/signal work, A8 media limits, Launcher integration and application compatibility work recorded. |
| December 15, A11 | Physical tests exposed YV12 black-video/memory loss, ColorFade crash trigger and CleanProfile startup failures; A11 was not accepted. |
| December 15, A11.1 | RGB565/YV12 guard, optional ColorFade and CleanProfile ProGuard correction; later physical acceptance, 40 sleep cycles, video/mixed-use tests. |
| December 15, handover | Physical touch/speaker and setup-center consented install reported passed. Factory reset and language screen confirmed. Recipient setup/account/update/persistence still pending. |
| Publication reviews | Source-only packaging and documentation; no new build, mount or device test. |

## Before and after

- A11 software VP8: black video and Lost RAM 60.9→127.2 MB in five seconds. A11.1: visible software video and 15-video Lost RAM range 62.6–64.4 MB. Different workloads, so these are separate observations rather than a controlled quantitative speedup ratio. A different A11 run reached 528 MB.
- A11 screen-off test crashed on cycle 10; A11.1 recorded 40/40 clean cycles after disabling ColorFade. The proprietary Mali defect remains.
- A11 CleanProfile had empty classes after ProGuard and failed at boot. A11.1 disabled that stripping and recorded no repeat. Device-tree correction is excluded from this partial package.
- Earlier legacy buffer imports could reuse another process's UMP handle; A4 shim bookkeeping imported foreign handles. The independent shim source is included under the scoped R2 owner Apache-2.0 approval; stock binaries remain excluded.

These historical reports establish finite tested outcomes, not long-term reliability or security maintenance.
