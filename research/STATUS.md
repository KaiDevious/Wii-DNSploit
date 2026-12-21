# Project status

## Target

- Original Nintendo Wii
- System Menu 4.3
- Wi-Fi
- No hardware modifications planned

## Current phase: controlled DNS observation and entry-point build validation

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
- [ ] Create a bootable Wii DNSploit homebrew application.
- [ ] Verify menu input, SD access, and recovery mode on real hardware.

## Planned homebrew environment

See [FEATURE_ROADMAP.md](FEATURE_ROADMAP.md) for the complete wishlist and [../homebrew/README.md](../homebrew/README.md) for the proposed module boundaries. The feature list is a design plan; none of the custom menus, browser, download manager, themes, sound system, or emulator integrations are currently implemented.

## Important distinction

A DNS redirect is not code execution. A DNS-assisted chain requires a separate, independently verified vulnerability or supported entry point. No Wii exploit is currently implemented or claimed working. The vendored str2hax tree is upstream code and is not yet an end-to-end verified build.

## Hardware limits

The original Wii does not natively output 2K/4K. An external scaler can upscale its standard-definition signal but cannot make the console render games at 2K/4K. 60 FPS depends on the game and is not a global performance switch. Emulation must be evaluated per system and game; newer-console emulation is generally beyond the Wii's capabilities.

## Hosting gate

The current resolver is deliberately restricted to loopback and a non-standard test port. It is not a public DNS endpoint. Do not deploy as a public recursive resolver. Any future external DNS service requires a provider that explicitly supports inbound UDP and TCP port 53, plus client restrictions, abuse controls, provider-policy review, and verified cost limits.

## Evidence standard

Treat domain names as observations, not exploit leads by themselves. Keep raw logs private, redact unrelated client information before sharing, and repeat tests before treating a difference as reproducible. A feature becomes verified only after real-hardware tests and reproducible evidence.
