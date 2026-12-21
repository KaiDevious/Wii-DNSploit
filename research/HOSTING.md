# Hosting research and constraints

## Current decision

No VPS provider has been verified as suitable. Do not point a Wii at an unverified address or publish a resolver until inbound UDP **and** TCP port 53, stable addressing, provider terms, and abuse controls are confirmed.

## Why GitHub Pages is not the DNS server

GitHub Pages serves static HTTP(S) files. It cannot listen for DNS packets on UDP/TCP port 53. The Pages site in this project is only a documentation/configuration interface.

## Free-hosting acceptance checklist

A candidate must provide all of the following without payment details or a paid trial:

- A persistent service (not a short-lived browser sandbox).
- Publicly reachable IPv4 or IPv6 suitable for the Wii's network.
- Inbound UDP port 53 and TCP port 53, or a documented DNS service that provides equivalent authoritative DNS functionality.
- Permission to operate DNS services under its acceptable-use policy.
- No surprise billing, automatic upgrade, or card requirement.
- A way to restrict queries and prevent becoming an open resolver.

If any requirement is not met, reject the provider.

## Alternatives

- Use a free managed authoritative DNS provider for a domain you control, if its terms and record configuration meet the use case. This is not the same as hosting a custom recursive resolver.
- Use a local test resolver on a device you control for development.
- Keep the browser control panel static and separate from the DNS data plane.

## No credentials

Never commit VPS passwords, API tokens, SSH private keys, or DNS provider credentials to this repository. Use GitHub Actions secrets only after the hosting provider and deployment architecture have been verified.
