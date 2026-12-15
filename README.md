**English** | [Türkçe](README_TR.md)

# TeknoSvtn OS 1.0

### Android restoration and engineering for General Mobile e-tab4

![scope: partial source-only](media/badge-scope.svg) ![reference: Android 7.1.2](media/badge-reference.svg) ![architecture: ARMv7](media/badge-architecture.svg) ![evidence: historical device tests](media/badge-evidence.svg) ![release: source](media/badge-visibility.svg)

A documented, unofficial **Android 7.1.2 / LineageOS 14.1** restoration project for **mehmet**, the Exynos 4412 / Mali-400 e-tab4 variant. The frozen **A11.1 personal build** is the historical physical-device reference. This repository shares a **partial source and engineering documentation package**.

> **Scope:** source patches, selected independent code and historical evidence. This package cannot reproduce or install the complete ROM. It contains no flashable images, GApps, APK payloads, proprietary vendor binaries or signing keys. Android 7 and the recorded WebView 119 lack current security support; encryption is unsupported and Bluetooth is unavailable.

## Explore the project

[Hardware](docs/HARDWARE.md) · [Development history](docs/DEVELOPMENT.md) · [Patch prerequisites](docs/PATCH_PREREQUISITES.md) · [Build scope](docs/BUILD.md) · [Test evidence](evidence/README.md) · [Known limitations](docs/KNOWN_LIMITATIONS.md) · [Licences](docs/LICENSING.md)

## Reference hardware and configuration

| Item | Recorded reference |
|---|---|
| Device | General Mobile e-tab4, **mehmet / willow**, micro-USB variant |
| SoC / graphics | Exynos 4412, quad-core ARMv7 / Mali-400 |
| Display / storage | 1280×800 / 16 GB-class eMMC |
| Tested configuration | CPU ceiling 1400 MHz, 256 MB ZRAM, historical SELinux **Enforcing** |
| Software | A11.1 Android 7.1.2 / LineageOS 14.1; personal tests used GApps |

[Hardware evidence and measurement limits](docs/HARDWARE.md). Nominal capacity and configured limits are not new hardware measurements.

## Development and engineering changes

| Stage | Recorded work |
|---|---|
| December 8–9, 2026 | v004 offline compatibility work and pinned source records; offline checks did not establish device acceptance. |
| December 10–11 | Failed Windows/Linux Fastboot RAM-transfer diagnostics; no unique root cause proved. |
| December 12–14 | Gralloc import bookkeeping, A7 power/regulator/signal work, media limits and application/Launcher integration. |
| December 15 | A11 physical failures, A11.1 workarounds and finite regression tests, then handover reset. Recipient setup checks remain pending. |

| Area | Historical problem → documented change |
|---|---|
| Graphics buffers | Foreign UMP handles could be reused across processes → independent gralloc wrapper tracks/imports handles. Stock userspace is excluded. |
| Software video | A11 YV12 path produced black video and memory loss → RGB565 conversion and a process-local YV12 failure guard. Proprietary Mali root defects remain. |
| Display power | A11 crashed on the tenth screen-off cycle → optional ColorFade disabled by `ro.display.disable_color_fade=1`; A11.1 recorded 40/40 clean cycles. |
| Multimedia / camera | Automatic decoder selection now consults advertised dimensions/block counts; HAL1 camera selection uses the legacy PhotoModule path. |
| Startup profile | A11 CleanProfile classes were stripped → A11.1 disabled that stripping. The excluded device-tree correction is documented rather than supplied here. |

[Chronology and before/after scope](docs/DEVELOPMENT.md) · [Exact flags, properties and excluded runtime dependencies](docs/PATCH_PREREQUISITES.md). Workarounds do not constitute a complete driver repair.

## Historical A11.1 test results

These are existing reports and finite measurements, **not new tests, a security certification or a warranty**.

| Observation | Recorded result and limit |
|---|---|
| Offline logical checks | 83/83 reported; not rerun for publication |
| Sleep / wake | 40/40 clean cycles |
| Consecutive video | 15 videos; Lost RAM 62.6–64.4 MB |
| Mixed use | 918 s; 0 crash / 0 ANR / 0 watchdog within that run; maximum SoC 67 C |
| Hardware H.264 | 1280×720 and 1280×800: 30.0 fps |
| Software VP8 / VP9 | Approximately 30 fps on the recorded test patterns |
| Software H.264 1080p | Light 29.6 fps; heavy 27.8 fps with a 551.7 ms (~552 ms) maximum interval |
| Browser retention | +11–16 MB exceeded the +10 MB target; no accumulating trend across repeats |
| Physical checks before reset | Touch, speaker and setup-center installation reported passed |
| After reset | Only the language screen user-confirmed; wizard, new-account Play install/update and persistence **PENDING_RECIPIENT** |

Five first-boot third-party ANRs and a Play JNI/background crash were observed separately from the zero-ANR mixed-use run. The older A11 five-second VP8 Lost RAM change (60.9→127.2 MB) and a different run's 528 MB peak had different conditions; no matched-workload improvement ratio is claimed. [Detailed results and caveats](evidence/results.json).

## Measurements and real historical screenshots

The reported test lasted **918 seconds**. Its **191 CSV samples span t=5–902 seconds**, a **897-second sampling window**. Grey edge intervals have no samples. U is an unaccounted-memory proxy, **not total used RAM or dumpsys Lost RAM**. [Definitions and numeric data](evidence/SAMPLING.json).

![Historical memory samples](media/memory.png)
![Historical SoC temperature samples](media/soc-temperature.png)
![Historical video performance](media/video-performance.png)

The following are real archived playback-test frames: landscape H.264 and portrait VP8. They contain no account/device identifier or textual image metadata and are not invented or post-reset setup evidence. The owner approved their publication; broader screenshot reuse is not automatically licensed.

![Real historical H.264 landscape frame](media/historical-h264-720p.png)
![Real historical VP8 portrait frame](media/historical-vp8-portrait.png)

## Included source and reproduction boundaries

- [A7 kernel tracked-source diff, base and configuration](kernel/PROVENANCE.json); [twelve generated/copied source origins](kernel/GENERATED_SOURCE_ORIGINS.json).
- [Five framework/camera patches](docs/PATCH_PROVENANCE.json), [three-file Apache Launcher Java subset](docs/LAUNCHER_SUBSET.json) and [independent gralloc source](src/gralloc/README.md).
- Engineering documents, historical numeric evidence, charts, selected test frames and [bilingual source-release notes](docs/RELEASE_NOTES.md).

Five component bases were verified **only for the touched files**, not every current HEAD or a complete ROM manifest. Five shipped/copied kernel files match their origins; seven generated outputs have identified inputs/rules, with six outputs not regenerated. Exact compiler provenance and complete corresponding-source reproduction remain open. No rebuild was performed for publication.

The device/vendor trees, setup-center source, full Launcher branding/assets and proprietary runtime components remain excluded where rights/provenance are unresolved. See [source separation](docs/SOURCE_SEPARATION.md) and [dependencies](docs/DEPENDENCIES.md). The reference build recipe is for a **disposable source checkout only, never the original working project**.

## Limitations, licences and contributions

Android 7.1.2/WebView 119 are obsolete security baselines. Bluetooth and storage encryption are unavailable; battery life and hours-long reliability were not measured. The Google-free build was not device-tested. RGB565 may introduce colour banding; heavy 1080p can stutter, so 720p is the tested recommendation. Recipient setup/account/update/persistence checks remain pending. [Full limitations](docs/KNOWN_LIMITATIONS.md).

There is **no blanket licence**: kernel material retains GPLv2/per-file terms; selected Android/Launcher and independent shim code follow Apache-2.0; original documentation/test summaries/charts use CC BY 4.0. The two historical screenshots have a separate owner publication permission. Preserve [LICENSE](LICENSE), [NOTICE](NOTICE) and upstream credits.

[Contribution and reporting guidance](CONTRIBUTING.md) · [Security policy](SECURITY.md). This is unofficial, has no current security-maintenance promise and is not endorsed by LineageOS, Google or General Mobile. The [`v1.0-source` release](https://github.com/vyslsrn/teknosvtn-os-etab4/releases/tag/v1.0-source) shares this partial source and documentation scope; it is not an installation kit.
