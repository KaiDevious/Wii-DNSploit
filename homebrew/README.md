# Homebrew architecture notes

The repository contains an early Wii homebrew application scaffold and a CI-built `boot.dol`. A successful CI build proves compilation and artifact packaging only; real Wii execution and controller/storage behavior still require hardware testing.

## Proposed modules

- `launcher/` — main menu, app catalog, menu-layout switcher, and safe mode.
- `input/` — Wii Remote / Classic Controller input abstraction and shortcut detection.
- `themes/` — theme manifest validation, preview, apply, and default restore.
- `audio/` — optional startup sound playback; failures must not block boot.
- `storage/` — SD-first file access, free-space checks, safe writes, optional supported internal-storage adapter, and the DNSA FAT32 formatter for SD/USB media.
- `downloads/` — download queue, cancellation, temporary files, path validation, and checksums.
- `browser/` — lightweight browser/portal experiments, not a promise of modern browser compatibility.
- `devkit-menu/` — diagnostics and developer tools.
- `kai-mod-menu/` — opt-in per-title mod/plugin manager.
- `emulators/` — isolated emulator launch integration and compatibility records.
- `recovery/` — safe-mode configuration reset and rollback support.

## FAT32 formatter (DNSA)

See [FAT32_FORMATTER.md](../research/FAT32_FORMATTER.md) for the current device-inspection prototype, library research, and write-safety gates.

The main-menu item now opens a read-only SD/USB sector-0 inspection prototype. It checks MBR signatures and reports basic primary-partition metadata. It does not format anything, parse GPT, or determine verified full-device capacity; hardware testing is still required. libogc currently selects the first supported USB mass-storage device, so disconnect other USB drives during inspection. This is not a safe target-selection mechanism for future formatting. A real implementation needs a verified Wii-compatible FAT32 formatting and, if needed, partitioning library; libfat mounting support alone is not a formatter.

Implementation order:
1. Read-only enumeration of SD and USB block devices.
2. Read-only partition-table and capacity inspection, with clear device identity.
3. Reject unknown, malformed, multi-target-ambiguous, or unsupported layouts.
4. Only after the inspection layer is proven: explicit device selection, a second destructive confirmation naming that device and capacity, safe unmount, formatting, remount, and verification.

Never target Wii NAND or an unselected device. Do not add raw writes until device identification and partition handling are reviewed and tested.

## Shared contracts

- Settings are versioned and validated; invalid settings fall back to defaults.
- SD is the default user-data destination. Internal storage is opt-in and must use a supported API.
- Network and download operations have timeouts and explicit failure states.
- No downloaded file is executed automatically.
- Plugins declare metadata and compatibility; unsupported plugins remain disabled.
- Theme and sound changes are reversible without modifying system titles.
- Keep the entry-point/installer separate from the long-lived menu application.

## Input chord specification

Requested chords:
- DevKit Menu: Wii Remote **A + 1 + 2 + Down + B**.
- Kai's Mod Menu: Wii Remote **A + 1 + 2 + Up + B**.

Confirm exact chord semantics during hardware testing. Provide on-screen access regardless of shortcut.

## Build and test status

The devkitPro/libogc build workflow successfully compiles and uploads `boot.dol` (see [successful build](https://github.com/KaiDevious/Wii-DNSploit/actions/runs/50708618698)). The controller-menu scaffold has also compiled successfully (see [menu build](https://github.com/KaiDevious/Wii-DNSploit/actions/runs/50708374249)). Neither result is a real-hardware test.

The application scaffold initializes video/text output and Wii Remote input, attempts SD mounting through libfat, and provides menu navigation with placeholder detail pages. The FAT32 formatter is not implemented. Test the DOL on hardware with Homebrew Channel before treating any input or storage behavior as verified.

This is deliberately not a System Menu replacement. It does not write NAND or automatically launch downloaded files.
