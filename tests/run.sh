#!/bin/bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d /tmp/xa-tests.XXXXXX)
trap 'rm -rf "$tmp"' EXIT
cc=${CC:-cc}
common=(-std=c99 -O2 -Wall -Wextra -Werror)
gc=(-ffunction-sections -fdata-sections -Wl,--gc-sections)

$cc "${common[@]}" -o "$tmp/sha256" tests/test_sha256.c core/sha256.c
"$tmp/sha256"
$cc "${common[@]}" -o "$tmp/power" tests/test_power_down.c
"$tmp/power"
$cc "${common[@]}" "${gc[@]}" -o "$tmp/mt76" tests/test_mt76.c core/mt76.c
"$tmp/mt76"
$cc "${common[@]}" -Wno-pointer-to-int-cast "${gc[@]}" -Itests/stubs -o "$tmp/usb" tests/test_usb_frames.c
"$tmp/usb"
$cc "${common[@]}" -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast "${gc[@]}" -Itests/stubs -pthread -o "$tmp/xinput" tests/test_xinput.c
"$tmp/xinput"
$cc "${common[@]}" -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast "${gc[@]}" -no-pie -Itests/stubs -o "$tmp/detour" tests/test_detour.c
"$tmp/detour"
$cc "${common[@]}" "${gc[@]}" -Itests/stubs -o "$tmp/linux" tests/test_linux_cleanup.c
"$tmp/linux"
