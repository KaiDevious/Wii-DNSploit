# Wii DNSploit

A research project for the original Nintendo Wii (System Menu 4.3) focused on DNS-assisted homebrew discovery, network compatibility, and reproducible testing.

> **Status:** early research / infrastructure prototype. This repository does not currently contain a verified Wii DNS endpoint, a tested exploit chain, or a working custom homebrew environment.

## Project goals

- Build a configurable DNS test service for a Wii on a network we own or administer.
- Record DNS behavior without collecting unrelated personal traffic.
- Redirect only explicitly configured test hostnames.
- Preserve normal DNS resolution for all other names.
- Research Wii network behavior and document verified findings.
- Validate the existing str2hax EULA entry-point implementation separately from the planned Wii DNSploit homebrew environment.

## Planned Wii DNSploit features

The post-entry-point feature plan includes a custom home menu and menu switcher, custom themes, optional startup sound, performance/stability work, DevKit Menu, Kai's Mod Menu, a lightweight browser, SD-first downloads, optional supported internal-storage saving, and emulator integrations.

- DevKit Menu shortcut: **A + 1 + 2 + DOWN + B**
- Kai's Mod Menu shortcut: **A + 1 + 2 + UP + B** (also accessible from the main menu)

These are planned features, not implemented claims. The original Wii cannot natively render 2K/4K output; external scalers can upscale its signal but do not make games render at those resolutions. 60 FPS and emulator compatibility are game/system-dependent. See [research/FEATURE_ROADMAP.md](research/FEATURE_ROADMAP.md) and [homebrew/README.md](homebrew/README.md).

## Important technical boundary

DNS only maps names to addresses. It cannot execute code on the Wii or, by itself, deliver an exploit. A successful DNS-assisted chain also needs a reachable HTTP(S) service and a vulnerability or supported homebrew entry point. HTTPS certificate validation, TLS versions, Wii browser behavior, and discontinued Nintendo services can all affect compatibility.

The project will not claim an exploit works until it has been reproduced and documented.

## Repository layout

- `dns/` — configurable DNS test resolver.
- `vendor/str2hax/` — complete upstream str2hax source and assets, pinned to Fullmetal5 commit `44b0eda1fc8af55759e62fa8ca5789b319d244be` under GPL-3.0.
- `tools/build-str2hax-site.sh` — packages the built Wii DNSploit ELF into the vendored str2hax EULA site.
- `research/` — protocol notes, exploit references, feature roadmap, and test plans.
- `homebrew/` — planned homebrew architecture and module boundaries.
- `config/features.json` — machine-readable feature plan, including the planned DNSA FAT32 formatter for SD and USB.
- `tests/` — automated tests.
- `.github/workflows/` — CI checks.

## Local development

Requires Python 3.11+.

```sh
python -m venv .venv
. .venv/bin/activate
pip install -r requirements.txt
pytest -q
```

The resolver defaults to loopback and is not an open public resolver. Do not expose it to the internet without a strict client allowlist, firewall rules, rate limits, and an operational security review.

The `Wii DNSploit str2hax entry-point build` workflow builds the homebrew ELF and packages it into a downloadable EULA site archive. This does not deploy the archive or configure DNS; the host must still serve plain HTTP for the Wii's original EULA host and path.

## Hardware target

- Console: original Nintendo Wii
- System Menu: 4.3
- Network: Wi-Fi
- Hardware modifications: none planned

## Safety and scope

Use only on consoles and networks you own or are authorized to test. Do not redirect unrelated users' traffic. Keep the console's normal DNS settings available so the test configuration can be reverted quickly.

## Status

See [research/STATUS.md](research/STATUS.md), [research/TEST_PLAN.md](research/TEST_PLAN.md), [research/FEATURE_ROADMAP.md](research/FEATURE_ROADMAP.md), and the [vendored str2hax implementation](vendor/str2hax/README.WII-DNSPLOIT.md). The imported entry point is upstream code, not a newly discovered exploit.
