# Project status

## Target

- Original Nintendo Wii
- System Menu 4.3
- Wi-Fi
- No hardware modifications

## Current phase: 1 — DNS infrastructure

- [x] Repository created.
- [x] Initial project documentation.
- [ ] DNS resolver prototype.
- [ ] Automated resolver tests.
- [ ] Select a free hosting platform that explicitly supports inbound DNS over UDP and TCP port 53.
- [ ] Verify Wii DNS behavior on a controlled test domain.
- [ ] Research a safe, documented homebrew entry point.

## Important distinction

A DNS redirect is not code execution. A DNS-assisted exploit requires a separate, independently verified vulnerability or entry point. No exploit is currently implemented or claimed working.

## Hosting gate

Do not deploy as a public recursive resolver. Before any public deployment, verify provider policy, static addressing, inbound UDP/TCP 53, client restrictions, abuse controls, and cost limits. Free web hosting alone is not sufficient for authoritative/recursive DNS service.
