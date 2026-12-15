#!/bin/sh
# A7 reference recipe for a separately obtained pinned source tree.
# GPL-2.0-only; never run inside a working tablet project.
set -eu
# This script changes its selected source checkout. It must be disposable.
: "${DISPOSABLE_SOURCE_ACK:?Set to YES only for a disposable checkout, never your original working project}"
test "$DISPOSABLE_SOURCE_ACK" = YES
: "${KERNEL_SOURCE:?Set a disposable source checkout}"
: "${CROSS_COMPILE:?Set an existing GCC 4.7 arm-linux-androideabi- prefix}"
: "${KERNEL_OUTPUT:?Set a separate output directory}"
BUNDLE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
cd "$KERNEL_SOURCE"
test "$(git rev-parse HEAD)" = 455b3a3cdebc02ad7b6da477851f625b552225ab
git diff --quiet
git diff --cached --quiet
git apply --check "$BUNDLE/a7-complete.patch"
git apply "$BUNDLE/a7-complete.patch"
mkdir -p "$KERNEL_OUTPUT"
cp "$BUNDLE/a7.config" "$KERNEL_OUTPUT/.config"
echo 7 > "$KERNEL_OUTPUT/.version"
export ARCH=arm KBUILD_BUILD_USER=builder KBUILD_BUILD_HOST=buildhost
export KBUILD_BUILD_TIMESTAMP='Sun Dec 13 20:00:00 TRT 2026'
make O="$KERNEL_OUTPUT" oldnoconfig
make O="$KERNEL_OUTPUT" -j2 zImage
