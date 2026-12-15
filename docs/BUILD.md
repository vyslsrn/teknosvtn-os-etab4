# Source and reproduction limits

This is a partial source bundle, not a turnkey ROM build. Existing source was read; no build, mount or device operation was run.

## Kernel

Obtain upstream tahamsaglam/willow at the full commit in [kernel provenance](../kernel/PROVENANCE.json). Apply `kernel/a7-complete.patch` once from that base. It combines all tracked changes, including the earlier seven compatibility patches and A7 power/signal changes; do not apply the earlier series again. The preparer reconstructed and byte-compared all 115 changed files in a small temporary directory. Existing A7 configuration and zImage matched the build-tree counterparts. No compiled kernel is supplied.

Use an existing ARM GCC 4.7 toolchain, exact recorded config and reference timestamp. [Reference recipe](../kernel/build-reference.sh) uses explicit disposable-source/output/toolchain variables; it was not executed. Its generic builder identity differs from the historical local identity, so byte-identical binaries are not promised. No compiler binaries are distributed; exact compiler commit/hash is not pinned here.

Twelve untracked assembly/generated source files appear in the old build tree (listed in provenance). R2 identified their Makefile inputs and recorded commands; five copied/shipped files match exactly, and embedded config decoding matches a7.config. Six other generated outputs were not regenerated. See [origin inventory](../kernel/GENERATED_SOURCE_ORIGINS.json). Therefore the bundle does not assert exact corresponding-source completeness or reproducible binary output. Full upstream tree retrieval/availability and a clean reconstruction/build were not performed.

## Android patch order

Apply frameworks-av 01 then 02; apply each base/native/camera patch in its matching upstream component. All five reverse-apply checks matched the already modified local files. Original Git metadata remains unreadable, but archived v004 pins were recovered and all six touched framework/camera source files matched public upstream after reversing the packaged patches. This verifies touched-file bases, not every current HEAD. No complete current pinned LineageOS manifest, device/vendor tree, full Launcher or setup-center source is included. Independent gralloc source is provided separately, without its proprietary runtime. Do not interpret these patches as a full build recipe for A11.1.

No installation commands or ROM payload are supplied. Never write factory/calibration/recovery partitions based on this source review package. Preserve owner-controlled backups and signing material privately.

## Safe reference use

**Never run the recipe in the original working project.** Obtain a disposable, clean checkout separately when a future build is authorised; use a separate output directory. The script modifies that disposable checkout and requires DISPOSABLE_SOURCE_ACK=YES. It was syntax-checked only. `oldnoconfig` is the existing Linux 3.0 target; the earlier draft incorrectly named `olddefconfig`. Exact configuration/binary reproduction is not established by this recipe. Do not execute it as part of publication review.

[Patch prerequisite table](PATCH_PREREQUISITES.md) records EXYNOS4_ENHANCEMENTS compiler flag propagation, required codec limits and ro.display.disable_color_fade=1 property packaging. The flags/property and proprietary runtime dependencies are not automatically supplied by the patches. The Launcher Java subset is also incomplete without compatible resources.

## Installation scope

This repository supplies no ROM, APK bundle or generic installation kit. The historical A11.1 personal build was installed and later factory-reset; the recipient's wizard/new-account/update/persistence checks remain pending. Do not derive flash/wipe instructions from these partial sources. Protect factory identity/calibration and private recovery backups; any future permanent operation needs separate owner approval. No signature/bootloader protection bypass is part of the documented work.
