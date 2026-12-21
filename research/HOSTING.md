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


## Privacy-preserving candidates reviewed (2026-12-20)

These services are useful to distinguish from the custom recursive resolver this project needs.

### Public RDNS — usable as a baseline, not as the project resolver

- Project: https://public-rdns.com/
- Public recursive DNS, no signup, no API key, no query logging claimed by its operator.
- Plain DNS (Do53) over IPv4 and IPv6 is documented, including an unfiltered Open tier at `37.27.125.213`.
- This is a third-party shared resolver. It does not let Wii-DNSploit install its own per-project DNS rules, and its operator's acceptable-use terms say not to hardcode the service in shipping appliances without contacting them.
- It may be used for ordinary connectivity testing, but it is not the Wii-DNSploit endpoint.

### Public ADNS — authoritative only

- Project: https://public-adns.com/
- Free authoritative DNS on UDP/TCP 53, zone files submitted by email, no web panel/API key, and no individual query logging claimed.
- Requires control of a domain and submitting its zone. It only answers authoritatively for hosted zones; it does not provide recursive forwarding for arbitrary Wii internet lookups.
- Therefore it cannot directly replace the Wii's normal system DNS resolver.

### Bulletproof.cx — authoritative only

- Project: https://bulletproof.cx/dns-hosting
- Advertises free authoritative DNS, no email/phone/ID KYC, and no query logs.
- Still requires a domain/zone and account number workflow; it is not a general-purpose recursive resolver and does not provide a custom Wii-facing recursive service.

### Rejected as a direct solution

Managed authoritative DNS providers (including ClouDNS, DNSExit, Gedo, PTRDNS, and similar services) host records for domains. They do not give this project a custom recursive DNS listener that can forward all unrelated queries while applying local rules. Some also require email or payment-card details, so they do not meet the user's stated privacy constraint.

## Current conclusion

No verified provider found so far meets all requirements simultaneously:
1. No personal information, email, phone, ID, or payment card required.
2. A persistent, publicly reachable service with UDP and TCP port 53.
3. Custom DNS rules for Wii-DNSploit.
4. Recursive forwarding for all ordinary DNS names.
5. Safe query restrictions and abuse controls.

Do not configure the Wii with an authoritative-only nameserver or a third-party recursive resolver and call it Wii-DNSploit. Continue researching only candidates that meet the full list. The successful Wii connectivity test with a public resolver proves basic DNS works; it does not validate a custom endpoint.


## Existing managed DNS path: NextDNS custom rewrites

A custom recursive server is not strictly necessary for the first controlled Wii test. An existing NextDNS profile can provide ordinary recursive DNS plus profile-specific rewrite records, without deploying a VPS.

- NextDNS documents profile DNS rewrites as custom A, AAAA, or CNAME answers, with up to 500 rewrites per profile: https://docs.nextdns.io/api-reference/profiles/rewrites
- Legacy IPv4 DNS uses linked-IP association so plain UDP/TCP DNS requests are attributed to the correct profile. The linked public IP must remain current; NextDNS documents this behavior here: https://help.nextdns.io/t/g9hmvan/what-is-linked-ip
- The user has previously used NextDNS on their network. Reusing that existing profile avoids a new hosting account or new provider signup.
- This is a managed DNS policy/rewrite path, not a self-hosted resolver. It cannot run arbitrary Python resolver logic or dynamically execute project rules.
- Use a dedicated test hostname and a controlled destination only. Do not rewrite Nintendo service, login, update, or other production hostnames.
- Before changing Wii DNS settings, confirm the correct profile-specific IPv4 endpoints in the NextDNS Setup page and verify the linked IP is active. Do not assume generic NextDNS addresses select the intended profile.
- Preserve the current known-working DNS settings so the Wii can be reverted easily.

### Proposed first test

1. Confirm the existing NextDNS profile is active for the current public network IP.
2. Add one harmless, dedicated test rewrite in that profile (no Nintendo or third-party production hostname).
3. Verify the rewrite using an independent DNS lookup through the profile.
4. Configure only the Wii's DNS to the profile-specific plain-DNS IPv4 endpoints.
5. Test normal Wii connectivity, then test the dedicated hostname if a Wii browser or homebrew test client can query it.
6. Remove the test rewrite and restore prior DNS settings after the test.

This provides a privacy-preserving first DNS-rule test without claiming that NextDNS is the project's own server. No credentials, profile IDs, linked-IP update tokens, or API keys belong in the repository.
