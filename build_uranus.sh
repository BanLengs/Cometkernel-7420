#!/bin/bash
# SPDX-License-Identifier: GPL-2.0-only
# Builds CometKernel V1.3 for a Galaxy S6 / S6 edge. The model decides the modem, the configuration and the kernel name.
# 依機型自動選擇數據機種類、設定和核心名稱。
#   ./build_uranus.sh SM-G9250 4        ->  3.10.108-CometKernel-V1.3-G9250-9x35   (Qualcomm MDM9635M)
#   ./build_uranus.sh SM-G920F 4        ->  3.10.108-CometKernel-V1.3-G920F-SS333       (Samsung Shannon)
#   ./build_uranus.sh SM-G9250 name     only prints the name / 只顯示名稱，不編譯
# Needs clang-12 and aarch64-linux-gnu- binutils in PATH, plus bc, flex, bison.
set -eo pipefail
cd "$(dirname "$0")"
BASE=CometKernel-V1.3
usage() { echo "usage: $0 MODEL [jobs|name]    MODEL: SM-G9250, SM-G920F, ..."; exit 2; }
[ -n "$1" ] || usage
M=$(printf %s "$1" | tr a-z A-Z); M=${M#SM-}
case $M in
  G9200|G9208|G9209|G920V|G920P|G920R4|SC-05G|G9250|G925V|G925P|G925R4|SC-04G|SCV31|404SC)
    MODEM=9x35 CFG=G9250_defconfig NEED=CONFIG_ESOC_MDM_4x DTB= ;;
  G920F|G920FD|G920I|G920S|G920K|G920L|G920T|G920A|G920W8|G925F|G925I|G925S|G925K|G925L|G925T|G925A|G925W8)
    MODEM=SS333 CFG=exynos7420-zerolte_defconfig NEED=CONFIG_SEC_MODEM_V1 DTB=G92X_universal.dtb ;;
  G928*|G9280|G9287*|N920*) echo "$M: Note 5 and S6 edge+ need their own configuration, not supported by this script"; exit 2 ;;
  *) echo "$M: unknown model"; usage ;;
esac
export LOCALVERSION="-$BASE-$M-$MODEM" ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu- CLANG_TRIPLE=aarch64-linux-gnu-
# not shown by this kernel (init/version.c); set so that the real account never gets into generated files
export KBUILD_BUILD_USER=build KBUILD_BUILD_HOST=build
echo "$M: modem $MODEM, $CFG, name 3.10.108$LOCALVERSION"
[ "$2" != name ] || exit 0
J=${2:-2}; case $J in *[!0-9]*|0) usage ;; esac
mk() { make CC=clang-12 HOSTCC=clang-12 "$@"; }
mk mrproper; mk "$CFG"
sed -i 's/^CONFIG_LOCALVERSION_AUTO=y/# CONFIG_LOCALVERSION_AUTO is not set/' .config
mk olddefconfig
if grep -q '^CONFIG_KSU=y' .config; then echo "KernelSU is on, stopping"; exit 3; fi
grep -q "^$NEED=y" .config || { echo "$NEED is off, wrong configuration"; exit 4; }
mk -j"$J" Image
[ -z "$DTB" ] || mk "$DTB"
[ "$(cat include/config/kernel.release)" = "3.10.108$LOCALVERSION" ] || { echo "wrong kernel name"; exit 5; }
echo "done: arch/arm64/boot/Image, $(cat include/config/kernel.release)"
