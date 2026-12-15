**English** | [Türkçe](README_TR.md)

# TeknoSvtn OS 1.0 for General Mobile e-tab4

Unofficial Android 7.1.2 / LineageOS 14.1 restoration work for **mehmet**, Exynos 4412, ARMv7 and Mali-400. This is a **partial source-only review package** referencing the frozen A11.1 personal build. It contains no flashable ROM or Google applications. Android 7 and the recorded WebView 119 lack current security support; data encryption is unsupported and Bluetooth does not work. Avoid sensitive use.

## Included scope

- [Kernel base, tracked-source diff and configuration](kernel/PROVENANCE.json), with a generic reference build recipe. Exact corresponding-source completeness remains open; see [build limitations](docs/BUILD.md).
- Five Apache-licensed framework/camera patches plus a three-file Launcher Java paging subset: decoder limits, software RGB565 conversion, YV12 failure guard, optional ColorFade and HAL1 camera selection. [Patch provenance](docs/PATCH_PROVENANCE.json).
- [Historical test evidence](evidence/README.md), [limitations](docs/KNOWN_LIMITATIONS.md), [licence inventory](docs/LICENSING.md), and [source release notes](docs/RELEASE_NOTES.md).

The device/vendor trees, full Launcher branding/icons and setup-center source are excluded pending rights/provenance resolution. Independent [gralloc shim source](src/gralloc/README.md) is included under the scoped owner-approved Apache-2.0 grant. This package cannot reproduce or install the complete ROM. No full-ROM manifest is claimed. See [dependency notes](docs/DEPENDENCIES.md).

## Historical A11.1 reference

Existing reports record 83/83 offline logical checks, 40/40 sleep/wake cycles, 15 consecutive videos with Lost RAM 62.6–64.4 MB, and 918 seconds of mixed use with zero crash/ANR/watchdog events and maximum SoC 67 C. H.264 hardware 720/800p measured 30 fps; software VP8/VP9 about 30 fps. Heavy software 1080p measured 27.8 fps with a 552 ms stall; lighter patterns 29.6 fps. These are finite historical tests, not a warranty.

Touch, speaker and setup-center installation passed before reset. Only the language screen was user-confirmed after reset. Wizard completion, new-account Play installation/update and persistence await the recipient. Five first-boot third-party ANRs and a Play background crash were observed separately. Browser retention +11–16 MB exceeded the +10 MB target, without an accumulating trend across repeats. [Detailed measurements](evidence/results.json).

## Licences and participation

There is no blanket project licence. Preserve [NOTICE](NOTICE), [LICENSE](LICENSE), upstream notices and component terms. Unresolved rights block affected content. This is not an official or maintained secure ROM, and is not endorsed by LineageOS, Google or General Mobile. No warranty or security maintenance is promised.

For reports and contributions, see [CONTRIBUTING.md](CONTRIBUTING.md) and [SECURITY.md](SECURITY.md). Suggested repository/tag: `teknosvtn-os-etab4`, `v1.0-source`; this source repository is private. [Türkçe](README_TR.md).

## Hardware and development

Reference: Exynos 4412 quad-core ARMv7, Mali-400, 1280×800 display, 16 GB-class eMMC; the tested CPU ceiling is 1400 MHz and ZRAM 256 MB. Physical RAM reservations differ from Android free memory. [Hardware evidence scope](docs/HARDWARE.md), [chronological development and before/after](docs/DEVELOPMENT.md), [patch prerequisites](docs/PATCH_PREREQUISITES.md), [source separation](docs/SOURCE_SEPARATION.md).

## Historical measurements and real screenshots

The report duration is **918 seconds**. The **191 CSV samples span t=5–902 seconds**, a 897-second window, with no samples in the shaded edge intervals. U is an unaccounted-memory proxy, not total used RAM and not dumpsys Lost RAM. See [metric definitions](evidence/SAMPLING.json).

![Historical memory samples](media/memory.png)
![Historical SoC temperature samples](media/soc-temperature.png)
![Historical video performance](media/video-performance.png)

Real archived test-pattern frames, visually reviewed for identifiers; no EXIF/text/timestamp metadata and no invented or reconstructed screen content. These images are historical playback evidence, not proof of post-reset setup completion. The owner explicitly confirmed publication rights for these two frames; they are not automatically licensed for broader reuse.

![Real historical H.264 landscape frame](media/historical-h264-720p.png)
![Real historical VP8 portrait frame](media/historical-vp8-portrait.png)

## Reproduction and review status

Use the reference kernel recipe **only in a disposable source checkout, never the original working project**. Read [build instructions and open gaps](docs/BUILD.md) first. Four Android component base commits were recovered from archived metadata and matched to public upstream touched files after reversing patches; this does not establish all current repository HEADs. The twelve untracked kernel files now have identified origins: five exact shipped copies and seven generated outputs. No rebuild was performed. This remains an incomplete source-only package for full ROM reproduction, with owner licence/identity decisions recorded; no public publication or GitHub Release has occurred.
