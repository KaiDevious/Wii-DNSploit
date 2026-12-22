# Project status

## Target

- Original Nintendo Wii
- System Menu 4.3
- Wi-Fi
- No hardware modifications planned

## Current phase: controlled DNS observation and harmless HTTP delivery planning

- [x] Repository and research structure.
- [x] Loopback-only DNS resolver prototype with an explicit client allowlist.
- [x] Automated tests for resolver behavior and safety validation.
- [x] DNS query-log fingerprinting and aggregate report comparison.
- [x] GitHub Pages research control center deployed.
- [x] Complete upstream str2hax source and assets imported under `vendor/str2hax/` with GPL-3.0 license and pinned source commit.
- [x] Repeatable System Menu / Internet Channel observation matrix documented.
- [x] User-reported Wii baseline: `cfh.wapp.wii.com` appeared in NextDNS logs when User Agreements was opened; the EULA page loaded normally.
- [ ] Capture exact EULA DNS query type/status and HTTP request details (not currently visible in the user's log view).
- [x] Document harmless controlled-host HTTP delivery architecture and pass criteria in [HTTP_TEST_PLAN.md](HTTP_TEST_PLAN.md).
- [x] Research free hosting candidates and document the TCP/80, redirect, stable-address, and original Host-header requirements; VPSFree.io ruled out; AeonFree identified as next candidate (signup challenge and HTTP behavior unverified; do not enable its optional Cloudflare CDN); x10Hosting temporarily unavailable due paused free signups; GoogieHost rejected due Cloudflare protection; ByetHost/HOKAS deprioritized due browser verification interstitials; InfinityFree deprioritized after user's Cloudflare verification failure (see [HTTP_TEST_PLAN.md](HTTP_TEST_PLAN.md)).
- [x] Test Cloudflare Workers and AwardSpace with the original EULA Host header; both fail routing (Worker 409/error 1001; AwardSpace Apache 404). Neither is a viable endpoint; see [HTTP_TEST_PLAN.md](HTTP_TEST_PLAN.md).
- [ ] Find and verify a different plain-HTTP host on TCP/80 that accepts the controlled test Host header before any Wii DNS rewrite.
- [ ] Run a harmless marker-page request from the Wii using only the controlled hostname.
- [ ] Reproduce any observed network differences across repeated runs.
- [x] Identify and vendor the documented str2hax EULA entry-point implementation.
- [x] Document str2hax architecture, component boundaries, evidence gaps, and Wii DNSploit implications in [STR2HAX_ANALYSIS.md](STR2HAX_ANALYSIS.md).
- [x] Add a build workflow that packages the Wii DNSploit homebrew ELF into the vendored str2hax EULA site.
- [x] Verify the integrated homebrew + str2hax build and artifact in GitHub Actions (build run 50935197801).
- [x] Pass an Apache mod_rewrite integration test against the generated EULA archive in CI (run 50936785076).\n- [ ] Verify EULA region/language behavior and controlled DNS/HTTP delivery on hardware.
- [x] Record the post-entry-point feature roadmap and module architecture.
- [x] Build a minimal Wii homebrew DOL in GitHub Actions.
- [x] Add controller-driven menu scaffold, diagnostics placeholders, and DNSA FAT32 Formatter placeholder.
- [ ] Test menu input and SD access on real Wii hardware.
- [x] Add a read-only SD/USB sector-0 and primary-MBR inspection prototype (hardware validation pending).
- [x] Add a guarded SD FAT32 formatter prototype for one existing MBR primary partition; destructive writes remain compile-time locked.
- [ ] Hardware-test SD detection, MBR partition preview, and final-LBA read on the actual Wii.
- [ ] Enable SD formatting only after the read-only hardware tests and confirmation UI are verified.
- [ ] Add safe USB identity selection before implementing USB formatting



- [x] Review Cloudflare Workers HTTP ingress versus Pages HTTPS behavior; experimentally verify that workers.dev and AwardSpace do not route the original Host header. See [HTTP_TEST_PLAN.md](HTTP_TEST_PLAN.md). No Wii DNS changes made.

- [x] Deploy the initial Cloudflare Worker HTTP status service and pass its automated endpoint smoke tests (2026-12-21); this verifies the Worker's own `workers.dev` hostname only, not Wii delivery or arbitrary Host-header routing. See [HTTP_TEST_PLAN.md](HTTP_TEST_PLAN.md). Wii DNS remains unchanged.

## Homebrew build status

GitHub Actions successfully compiled and uploaded the `boot.dol` artifact in run [50708618698](https://github.com/KaiDevious/Wii-DNSploit/actions/runs/50708618698). The controller-menu scaffold build also passed in run [50708374249](https://github.com/KaiDevious/Wii-DNSploit/actions/runs/50708374249). The read-only SD/USB inspection and menu integration compiled successfully in run [50709797044](https://github.com/KaiDevious/Wii-DNSploit/actions/runs/50709797044). The SD FAT32 formatter prototype compiled in run [50712149407](https://github.com/KaiDevious/Wii-DNSploit/actions/runs/50712149407), commit `05e291e159da470746f4b87c8b9b9e173a7df484`; artifact [wii-dnsploit-homebrew](https://github.com/KaiDevious/Wii-DNSploit/actions/runs/50712149407/artifacts/17400069011). The latest repository test suite passed in run [50712172043](https://github.com/KaiDevious/Wii-DNSploit/actions/runs/50712172043). These are CI build/test results, not proof of execution on a physical Wii. The formatter currently supports only an existing single MBR SD partition; destructive writes are compile-time locked pending hardware validation. USB writes remain disabled.

## Planned homebrew environment

See [FEATURE_ROADMAP.md](FEATURE_ROADMAP.md) for the complete wishlist and [../homebrew/README.md](../homebrew/README.md) for the proposed module boundaries. The custom menus, browser, download manager, themes, sound system, and emulator integrations are not yet implemented as complete features.

## Important distinction

A DNS redirect is not code execution. The build workflow packages the upstream str2hax entry point with the current homebrew ELF, but this does not establish compatible hosting, DNS routing, or execution on hardware. No Wii DNSploit-authored exploit chain is claimed.

## Hardware limits

The original Wii does not natively output 2K/4K. An external scaler can upscale its standard-definition signal but cannot make the console render games at 2K/4K. 60 FPS depends on the game and is not a global performance switch. Emulation must be evaluated per system and game; newer-console emulation is generally beyond the Wii's capabilities.

## Hosting gate

The current resolver is deliberately restricted to loopback and a non-standard test port. It is not a public DNS endpoint. Do not deploy as a public recursive resolver. Any future external DNS service requires a provider that explicitly supports inbound UDP and TCP port 53, plus client restrictions, abuse controls, provider-policy review, and verified cost limits.

For the first network-delivery prototype, follow [HTTP_TEST_PLAN.md](HTTP_TEST_PLAN.md): a project-controlled hostname, a verified plain-HTTP host, and a harmless marker page. Do not rewrite Nintendo production hostnames.

## Evidence standard

Treat domain names as observations, not exploit leads by themselves. Keep raw logs private, redact unrelated client information before sharing, and repeat tests before treating a difference as reproducible. A feature becomes verified only after real-hardware tests and reproducible evidence.

## FAT32 formatter research

See [FAT32_FORMATTER.md](FAT32_FORMATTER.md) for the custom FAT32 metadata writer, supported single-MBR-partition scope, compile-time write lock, and hardware-validation gates.


## Public HTTP hosting milestone — 2026-12-22

- [x] Provisioned a temporary Ubuntu 26.04 LTS VPS at `195.123.6.193` (user-reported console and Apache setup).
- [x] External GitHub Actions test verified public IPv4 TCP/80 and the original `Host: cfh.wapp.wii.com` with `/eula/049/en.html` returning HTTP 200, `text/html`, and the harmless marker. Run [51114269581](https://github.com/KaiDevious/Wii-DNSploit-VPS/actions/runs/51114269581). This verifies HTTP routing only.
- [x] CI builds the str2hax site archive, tests its EULA route and payload PNG using Apache `mod_rewrite`, and publishes the ZIP plus SHA-256 checksum at [the public download directory](https://kaidevious.github.io/Wii-DNSploit/downloads/).
- [x] CI independently downloads the published ZIP and checksum, verifies SHA-256, and checks the ZIP integrity. Build run [51116373312](https://github.com/KaiDevious/Wii-DNSploit/actions/runs/51116373312).
- [ ] Deploy the checksum-verified archive to the VPS and pass local Apache checks on the real VPS.
- [ ] Only after VPS deployment review, decide whether to run a separate harmless controlled-host test from the physical Wii. No Wii DNS changes have been made.
- [ ] No claim of Wii compatibility or code execution; the physical console has not yet tested the server.
