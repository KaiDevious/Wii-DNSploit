# Homebrew architecture notes

The repository contains an early Wii homebrew application scaffold and a CI-built `boot.dol`. A successful CI build proves compilation and artifact packaging only; real Wii execution and controller/storage behavior still require hardware testing.

The `str2hax` build workflow also packages the corresponding `homebrew/boot.elf` as the payload in an upstream EULA entry-point site archive. The artifact can be downloaded from the workflow run alongside `boot.dol`; it is not deployed automatically, and host/DNS compatibility and execution on real hardware remain unverified.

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

The main-menu item opens a read-only SD partition preview and a guarded FAT32 formatter prototype. The SD writer formats only an existing single MBR primary partition, verifies the final partition LBA, rebuilds FAT32 metadata, updates the partition type, and checks that libfat can remount it. It does not repartition, parse GPT, or establish physical-card capacity beyond the MBR partition extent. Destructive writes are compile-time locked until read-only detection and target selection pass real-Wii hardware tests. USB formatting is disabled because libogc currently selects the first supported USB mass-storage device/LUN without a safe identity picker.

Implementation and validation status:
1. SD read-only MBR preview and final-LBA check are implemented; real-Wii testing is pending.
2. A single-partition FAT32 metadata writer and final confirmation flow are implemented but destructive writes are locked by `DNSA_FORMATTER_WRITE_ENABLED 0`.
3. Enable SD writes only after the preview, bounds checks, and confirmation UI are hardware-tested.
4. USB requires reliable device/LUN identification and an explicit selector before any write path is added.

Never target Wii NAND or an unselected device. The current formatter prototype has not formatted real media.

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
