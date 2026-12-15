# Component licence inventory

| Component | Terms and evidence | Publication scope |
|---|---|---|
| Kernel cumulative tracked diff/config/recipe | Linux GPL version 2 only; base COPYRIGHT/COPYING and per-file terms remain authoritative | Included; reconstruction of all 115 changed tracked files verified locally. R2 identifies all twelve origins; five exact shipped copies and decoded config match. Six other generator outputs not regenerated. Not a complete corresponding-source offer. |
| frameworks/av, base, native, Camera2 patches | Apache-2.0 verified in touched existing source headers; supplied notices | Included, reverse-apply checks passed; four touched-file base commits recovered and verified against public upstream; complete current HEADs unverified |
| New documentation/evidence/charts | Owner approved CC BY 4.0 in R2; attribution vyslsrn | Included under scoped grant |
| Device tree | Missing explicit licence grant | Excluded |
| Independent gralloc shim | A13 owner attribution and R2 Apache-2.0 approval | Three source files included; stock binary excluded |
| Launcher changes/brand/third-party icons | Mixed provenance and assets; incomplete review | Excluded |
| Google apps, proprietary HALs/firmware, APKs | No verified redistribution grant in this task | Excluded |

Linux/Android/LineageOS and original authors retain their rights. Licence texts do not grant rights over unrelated files. This bundle cannot satisfy every obligation associated with prior personal binary handover: GPL/AGPL app sources and full ROM source inventory require separate completion. No new ownership or blanket licence is asserted.

R2 includes a Java-only three-file Launcher paging diff under existing Apache-2.0 headers and Trebuchet NOTICE. Branding/resources are excluded. Owner approved Apache-2.0 for independently owned code and CC BY 4.0 for original documentation/test summaries/charts in R2; screenshot publication rights were also confirmed. The gralloc files are included on the existing A13 owner-attribution basis; ambiguous inherited code stays excluded. See [separation review](SOURCE_SEPARATION.md). No upstream licence is replaced.
