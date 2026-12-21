# Wii DNSploit feature roadmap

This document records the planned post-entry-point environment. Items are goals, not claims that the feature already exists. Implementation begins only after the homebrew entry point and a safe boot/recovery path are verified.

## Status key

- **Planned** — accepted project goal; no implementation claimed.
- **Research** — feasibility or compatibility needs investigation.
- **Prototype** — partial implementation exists.
- **Verified** — tested on a real Wii and evidence recorded.

Current feature status: all user-facing system features below are **Planned** or **Research**. The imported str2hax source is a separate entry-point component; it is not the menu/OS.

## A. Wii DNSploit Home Menu

- [ ] Custom home menu / launcher with a switcher for supported menu layouts.
- [ ] Wii-inspired and alternate themes; theme preview, apply, restore-default, and safe-mode fallback.
- [ ] Startup sound selection, volume control, mute, and default-sound restore. Sound is optional and must not delay boot.
- [ ] Settings panel for theme, sound, storage preference, network, updates, and parental/safety options.
- [ ] App and homebrew launcher with metadata, icons, sorting, favorites, and launch status.
- [ ] Recent items, favorites, search/filter, and configurable shortcuts.
- [ ] System information page (System Menu version, IOS, storage, free space, network status, installed homebrew).
- [ ] Crash log / diagnostic export with private data excluded by default.
- [ ] Recovery mode that can disable custom themes and startup sound if a setting causes a boot loop.

## B. Custom menus and input

### DevKit Menu
- Shortcut requested: **A + 1 + 2 + DOWN + B**.
- Development-oriented tools: system/build information, logs, diagnostics, test launchers, and safe configuration controls.
- Clearly label experimental functions; no pretend debug privileges or unsupported hardware access.

### Kai's Mod Menu
- Shortcut requested: **A + 1 + 2 + UP + B**.
- Also reachable from the main menu.
- User-created mod/plugin catalog, per-title enable/disable, profiles, and configuration.
- Plugins must declare supported titles/versions, permissions, and whether they modify game memory or files. Keep mods opt-in and reversible.
- Avoid global patches by default; provide per-game profiles and a restore option.

### Shortcut implementation notes
- Verify the exact Wii Remote button mapping and avoid conflicts with game controls or system-menu input.
- Require a deliberate button chord with a short hold/debounce window; include an alternate menu route for accessibility and controller variants.
- Do not intercept shortcuts while a game or another application owns input unless the user explicitly enables a supported overlay.

## C. Browser replacement

- [ ] A lightweight homebrew browser/portal independent of the discontinued Internet Channel.
- [ ] Bookmark/favorites, address entry, basic history, and clear-history control.
- [ ] HTTPS support only where the Wii's TLS and certificate constraints permit; display failures honestly.
- [ ] Download prompts, file type/size display, cancellation, and checksum verification where available.
- [ ] No automatic execution of downloaded files; user must explicitly choose to launch compatible homebrew.
- [ ] Warn before opening unknown or untrusted sources.
- [ ] Prefer a small compatible web renderer or curated homebrew portal over promising a modern desktop browser. The Wii cannot run a current Chromium/Firefox-class browser.

## D. Storage and download manager

- [ ] SD card is the default download destination.
- [ ] Optional internal-storage destination only where a supported, documented API permits it; never assume unrestricted NAND filesystem access.
- [ ] Show destination, file size, free space, progress, pause/cancel, and completion.
- [ ] Validate paths, reject traversal, avoid overwriting without confirmation, and write to a temporary file before final rename.
- [ ] SD card browser with folders, rename, delete, and safe eject guidance.
- [ ] Optional backup/export of Wii DNSploit settings to SD.
- [ ] **FAT32 Formatter (DNSA):** offer SD-card and USB-drive targets, detect device/partition and capacity, show a clear destructive warning, require a second confirmation naming the target, unmount before formatting, create a compatible FAT32 volume, then remount and verify it.
- [ ] Formatter must refuse ambiguous/multiple-partition layouts it cannot safely identify; never format Wii NAND or any unselected device. USB support must be tested across supported adapters and devices.
- [ ] Never store passwords, Wi-Fi credentials, or private tokens in plaintext configuration.

## E. Performance and stability

- [ ] Measure cold-start time, menu frame time, memory use, and storage I/O before optimizing.
- [ ] Lazy-load icons/backgrounds, cache decoded assets, and keep animations optional.
- [ ] Avoid expensive full-screen effects and excessive background polling.
- [ ] Keep startup sound and network checks asynchronous/non-blocking.
- [ ] Add watchdog/timeouts for network operations and graceful failure when offline.
- [ ] Maintain a low-memory mode and safe defaults.
- [ ] Do not promise higher game frame rates: a launcher cannot generally make a game's CPU/GPU workload faster.

## F. Video and display targets

- [ ] Support the Wii's native display modes and correct aspect ratio; provide overscan and progressive-scan settings where supported.
- [ ] Design menus to look crisp at 480p and remain readable on modern TVs.
- [ ] Investigate external HDMI scalers/upscalers as separate hardware accessories.
- [ ] **2K/4K at 60 FPS is not a software feature the original Wii can natively deliver.** The console's video output and hardware are limited; an external scaler may upscale the signal but does not create native 2K/4K rendering or guarantee 60 FPS game performance.
- [ ] Distinguish display refresh, game frame rate, and upscaled output in all documentation.

## G. Emulation

- [ ] Create an emulator compatibility matrix by system, emulator, game, and performance result.
- [ ] Prioritize older, less demanding systems with established Wii homebrew emulators.
- [ ] Investigate controller mapping, save states, save import/export, per-system settings, and SD-based ROM browsing.
- [ ] Require users to provide legally obtained game files; do not bundle copyrighted ROMs, BIOS files, or firmware.
- [ ] Treat newer-console emulation as research only. The Wii's CPU, memory, and GPU make modern-console emulation unrealistic; compatibility must be measured per system/game.
- [ ] Keep emulator cores separate from the main menu so failures do not compromise the launcher.

## H. Updates, safety, and recovery

- [ ] Versioned update manifest with signed/checksummed release assets.
- [ ] Show changelog and require confirmation before updating.
- [ ] Keep previous known-good configuration and provide rollback.
- [ ] Verify downloaded files before use; never execute arbitrary update content from an untrusted URL.
- [ ] Export diagnostics with personal/network data redacted.
- [ ] Document uninstall/restore steps before any system-level modification.
- [ ] No NAND writes or system-title replacement until a verified recovery plan exists.

## Implementation phases

1. **Entry-point validation:** build imported components, identify target region/language, and document a controlled test. No custom environment is assumed to exist yet.
2. **Homebrew foundation:** bootable app skeleton, controller input, SD access, settings format, logging, and recovery path.
3. **Menu foundation:** main launcher, menu switcher, DevKit Menu, and Kai's Mod Menu (shortcuts plus on-screen access).
4. **Personalization:** themes, startup sound, settings, favorites, and diagnostics.
5. **Storage/browser:** SD file manager and download manager first; then a realistic lightweight browser.
6. **Performance:** benchmark and optimize the launcher, not promise arbitrary game boosts.
7. **Emulation:** add compatible older-system emulators and publish measured compatibility.
8. **Long-term research:** display scaling and any newer-system emulation remain clearly marked as external-hardware or infeasible research.

## Current hardware reality

The target is the original Wii. Its native video output is standard-definition (up to 480p in supported modes), not native 1440p/4K. It has limited CPU, GPU, and memory compared with modern consoles. An external scaler can upscale a video signal, but it cannot make the Wii render games at 4K or turn an unsupported emulator into a playable one.

## Acceptance rule

A feature moves to **Verified** only after its implementation, supported Wii model/System Menu/IOS, test steps, and observed result are recorded. A CI build or emulator screenshot alone does not establish real-hardware compatibility.
