# Homebrew architecture notes

This directory is reserved for the future Wii DNSploit homebrew environment. It intentionally contains no fabricated executable or claimed working menu yet.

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

The menu includes a clearly marked placeholder for a future FAT32 formatter covering SD cards and USB drives. It does not format anything yet. A real implementation needs a verified Wii-compatible FAT32 formatting/partitioning library; libfat mounting support alone is not a formatter. The formatter must identify the exact target, report capacity and partition layout, require explicit destructive confirmation, unmount cleanly, format only the selected removable volume, and verify the result. Refuse unsupported or ambiguous layouts. Never target internal NAND.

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

Before implementing, confirm whether these buttons are intended on one Wii Remote, whether B is held as the trigger or part of the chord, and whether the shortcut should work from the Home Menu only. Provide on-screen access regardless of shortcut.

## Build status

No homebrew executable is present in this scaffold. First select and verify the devkitPro/libogc toolchain, then add a minimal app with a controller-input test and SD read-only test before implementing system features.

## Initial application scaffold

The repository now includes `source/main.c` and a devkitPro Makefile. The first build target is a minimal Wii homebrew DOL that initializes video/text output, initializes Wii Remote input, attempts SD mounting through libfat, displays the planned module list, and exits on HOME.

Build automation: [homebrew-build.yml](../.github/workflows/homebrew-build.yml). A successful CI build will produce a `boot.dol` artifact; it still must be tested on hardware before being called verified.

This is deliberately not a system-menu replacement. It does not write NAND or automatically launch downloaded files. The menu entries are placeholders until their modules are implemented.
