# Review Fixes Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [x]`) syntax for tracking.

**Goal:** Fix the confirmed review findings without changing controller behavior on valid inputs.

**Architecture:** Keep the existing single driver thread, Usbd DPC and XAM thread. Add small host-testable helpers where hardware boundaries prevent direct tests; keep production changes local to existing files.

**Tech Stack:** C99, PowerPC Xbox 360, libusb, Python 3, OpenXeChain.

**Spec:** Review findings in the user conversation; `HANDOFF.md` selects `build/shutdown-notify` for subsequent changes.

## Global Constraints

- No new dependencies.
- Preserve Usbd calls on its DPC and XAM calls on the XAM thread.
- No floating point in system DLL code.
- Do not commit, push or install on the console without an explicit request.
- Verify each behavioral fix with a test that fails before the fix.

## Review Focus

- Malformed firmware must be rejected before any out-of-bounds access.
- Short USB transfers must never expose stale bytes to protocol parsers.
- Failed XAM initialization or binding must not publish an active controller.
- Adapter replacement must not consume frames from the previous session.
- Linux shutdown must leave no submitted transfer or allocated transfer buffer.

---

### Task 1: Firmware validation and allocation cleanup

**Files:** `core/mt76.c`, `core/mt76.h`, `xbox360/xa_plugin.c`, `tests/test_mt76.c`

- [x] Add a failing test for overflowing ILM/DLM lengths and valid boundary lengths.
- [x] Run the test and confirm rejection fails for `0xffffffff + 1`.
- [x] Add a small firmware-layout validator and use it before firmware upload; free rejected buffers in `load_all_firmware()`.
- [x] Run the new and existing host tests.

### Task 2: USB transfer lengths and RX lifecycle

**Files:** `xbox360/platform_360.c`, `xbox360/platform_360.h`, `tests/test_usb_frames.c`

- [x] Add failing tests for short FCE headers, declared lengths above actual data, short control reads and stale RX frames across adapter sessions.
- [x] Confirm each test fails on the old helpers.
- [x] Validate against actual transfer lengths and reset the RX ring when starting a new adapter session.
- [x] Run the USB and existing host tests.

### Task 3: XInput initialization and bind failures

**Files:** `xbox360/xa_plugin.c`, `xbox360/xinput_360.c`, `xbox360/xinput_360.h`, `tests/test_xinput.c`

- [x] Add failing tests for thread-start failure, final initialization failure and unsuccessful `XamUserBindDeviceCallback`.
- [x] Confirm old behavior incorrectly publishes active pads.
- [x] Propagate initialization and bind failures; do not map `0xff` to user 0 or activate a failed bind.
- [x] Run XInput and existing host tests.

### Task 4: Detour installation quiescence

**Files:** `xbox360/detour.c`, `xbox360/detour.h`, `xbox360/xinput_360.c`

- [x] Add a host test showing that installation must not write remaining instructions while an old caller is inside the patched prefix.
- [x] Confirm the test fails on the old sequence.
- [x] Use the existing shutdown quiescence or kernel processor synchronization before writing the remaining instructions; preserve the park/release sequence.
- [x] Run detour tests and the Xbox build checks.

### Task 5: Linux transfer cleanup

**Files:** `linux/main.c`, `tests/test_linux_cleanup.c`

- [x] Add a failing lifecycle test for partial allocation failure and normal shutdown.
- [x] Track submitted transfers, cancel them, drain callbacks, then free transfers and buffers before closing libusb.
- [x] Run the lifecycle test and Linux build when libusb headers are available.

### Task 6: Toolchain and final verification

**Files:** generated build outputs only; update `HANDOFF.md` after verification.

- [x] Restore OpenXeChain from the Codex-recorded OpenXeChain/buildscript process; `/tmp/xa-openxechain.kkGCkS` was removed by the host.
- [x] Run all host tests, Pyright, `git diff --check` and the full Xbox build with XEX/no-FP checks.
- [x] Review the final diff, remove generated files not required by the deliverable and report hardware checks separately.
