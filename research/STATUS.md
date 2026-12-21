# Project status

## Target

- Original Nintendo Wii
- System Menu 4.3
- Wi-Fi
- No hardware modifications planned

## Current phase: controlled DNS observation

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
- [ ] Build the imported implementation with a reproducible Wii toolchain.
- [ ] Verify EULA region/language behavior and controlled DNS/HTTP delivery on hardware.

## Important distinction

A DNS redirect is not code execution. A DNS-assisted chain requires a separate, independently verified vulnerability or supported entry point. No Wii exploit is currently implemented or claimed working.

## Hosting gate

The current resolver is deliberately restricted to loopback and a non-standard test port. It is not a public DNS endpoint. Do not deploy as a public recursive resolver. Any future external DNS service requires a provider that explicitly supports inbound UDP and TCP port 53, plus client restrictions, abuse controls, provider-policy review, and verified cost limits.

## Evidence standard

Treat domain names as observations, not exploit leads by themselves. Keep raw logs private, redact unrelated client information before sharing, and repeat tests before treating a difference as reproducible.
