# Wii DNSploit

A research project for the original Nintendo Wii (System Menu 4.3) focused on DNS-assisted homebrew discovery, network compatibility, and reproducible testing.

> **Status:** early research / infrastructure prototype. This repository does not currently contain a Wii exploit or a working homebrew launcher.

## Project goals

- Build a configurable DNS test service for a Wii on a network we own or administer.
- Record DNS behavior without collecting unrelated personal traffic.
- Redirect only explicitly configured test hostnames.
- Preserve normal DNS resolution for all other names.
- Research Wii network behavior and document verified findings.
- Test against emulators and controlled test domains before using a physical console.

## Important technical boundary

DNS only maps names to addresses. It cannot execute code on the Wii or, by itself, deliver an exploit. A successful DNS-assisted chain also needs a reachable HTTP(S) service and a vulnerability or supported homebrew entry point. HTTPS certificate validation, TLS versions, Wii browser behavior, and discontinued Nintendo services can all affect compatibility.

The project will not claim an exploit works until it has been reproduced and documented.

## Repository layout

- `dns/` — configurable DNS test resolver.
- `vendor/str2hax/` — complete upstream str2hax source and assets, pinned to Fullmetal5 commit `44b0eda1fc8af55759e62fa8ca5789b319d244be` under GPL-3.0.
- `research/` — protocol notes, exploit references, and test plans.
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

## Hardware target

- Console: original Nintendo Wii
- System Menu: 4.3
- Network: Wi-Fi
- Hardware modifications: none planned

## Safety and scope

Use only on consoles and networks you own or are authorized to test. Do not redirect unrelated users' traffic. Keep the console's normal DNS settings available so the test configuration can be reverted quickly.

## Status

See [research/STATUS.md](research/STATUS.md), [research/TEST_PLAN.md](research/TEST_PLAN.md), and the [vendored str2hax implementation](vendor/str2hax/README.WII-DNSPLOIT.md). The imported entry point is upstream code, not a newly discovered exploit.
