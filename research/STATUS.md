# Project status

## Target

- Original Nintendo Wii
- System Menu 4.3
- Wi-Fi
- No hardware modifications planned

## Current phase: controlled DNS observation and homebrew scaffold validation

- [x] Repository and research structure.
- [x] Loopback-only DNS resolver prototype with an explicit client allowlist.
- [x] Automated tests for resolver behavior and safety validation.
- [x] DNS query-log fingerprinting and aggregate report comparison.
- [x] GitHub Pages research control center deployed.
- [x] Complete upstream str2hax source and assets imported under `vendor/str2hax/` with GPL-3.0 license and pinned source commit.
- [x] Repeatable System Menu / Internet Channel observation matrix documented.
- [ ] Collect real Wii baseline and service DNS captures.
- [ ] Reproduce any observed network differences across repeated runs.
- [x] Identify and vendor the documented str2hax EULA entry-point implementation.
- [x] Add a component-build workflow for the chain builder, PowerPC loader, and loader stub.
- [ ] Resolve CI toolchain container/build errors and obtain reproducible component artifacts.
- [ ] Verify EULA region/language behavior and controlled DNS/HTTP delivery on hardware.
- [x] Record the post-entry-point feature roadmap and module architecture.
- [x] Build a minimal Wii homebrew DOL in GitHub Actions.
- [x] Add controller-driven menu scaffold, diagnostics placeholders, and DNSA FAT32 Formatter placeholder.
- [ ] Test menu input and SD access on real Wii hardware.
- [x] Add a read-only SD/USB sector-0 and primary-MBR inspection prototype (hardware validation pending).
- [ ] Select and validate a Wii-compatible FAT32 formatting/partitioning implementation; FatFs `f_mkfs` research is documented, but compatibility with the project's libfat build is unverified.
- [ ] Implement formatting only after read-only detection, explicit target confirmation, and hardware validation.

## Homebrew build status

GitHub Actions successfully compiled and uploaded the `boot.dol` artifact in run [50708618698](https://github.com/KaiDevious/Wii-DNSploit/actions/runs/50708618698). The controller-menu scaffold build also passed in run [50708374249](https://github.com/KaiDevious/Wii-DNSploit/actions/runs/50708374249). The new read-only SD/USB inspection and menu integration compiled successfully in run [50709797044](https://github.com/KaiDevious/Wii-DNSploit/actions/runs/50709797044). A later small UI warning and USB-session adjustment are awaiting their own build. These are CI build results, not proof of successful execution on a physical Wii. The DNSA menu now opens a read-only SD/USB MBR inspection prototype. It cannot format media, parse GPT, or report verified full-device capacity. Hardware validation is still pending.

## Planned homebrew environment

See [FEATURE_ROADMAP.md](FEATURE_ROADMAP.md) for the complete wishlist and [../homebrew/README.md](../homebrew/README.md) for the proposed module boundaries. The custom menus, browser, download manager, themes, sound system, and emulator integrations are not yet implemented as complete features.

## Important distinction

A DNS redirect is not code execution. A DNS-assisted chain requires a separate, independently verified vulnerability or supported entry point. No Wii exploit is currently implemented or claimed working. The vendored str2hax tree is upstream code and is not yet an end-to-end verified build.

## Hardware limits

The original Wii does not natively output 2K/4K. An external scaler can upscale its standard-definition signal but cannot make the console render games at 2K/4K. 60 FPS depends on the game and is not a global performance switch. Emulation must be evaluated per system and game; newer-console emulation is generally beyond the Wii's capabilities.

## Hosting gate

The current resolver is deliberately restricted to loopback and a non-standard test port. It is not a public DNS endpoint. Do not deploy as a public recursive resolver. Any future external DNS service requires a provider that explicitly supports inbound UDP and TCP port 53, plus client restrictions, abuse controls, provider-policy review, and verified cost limits.

## Evidence standard

Treat domain names as observations, not exploit leads by themselves. Keep raw logs private, redact unrelated client information before sharing, and repeat tests before treating a difference as reproducible. A feature becomes verified only after real-hardware tests and reproducible evidence.


## FAT32 formatter research

See [FAT32_FORMATTER.md](FAT32_FORMATTER.md) for the libogc storage-interface findings, read-only partition-inspection behavior, FatFs API research, and required safety gates. No destructive formatting code is implemented.
