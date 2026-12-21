# str2hax Reference Analysis

**Status:** Major research reference; source vendored for study  
**Upstream:** https://github.com/Fullmetal5/str2hax  
**Purpose:** Document the architecture and identify what Wii DNSploit must implement independently. This document is analysis, not a claim that the exploit has run on our console.

## Why this matters

str2hax demonstrates a Wii entry path through the built-in User Agreements flow. It does not depend on the separately installed Internet Channel. That makes it relevant to our current test setup, where the Internet Channel is not installed.

The upstream project describes itself as an implementation of CVE-2009-0689. Its source includes a web entry page, hosting/rewrite configuration, build scripts, a PowerPC loader, and payload packaging tools. DNS is only one part of the overall delivery path.

## Architecture: separate responsibilities

1. **Wii entry point** — the console's built-in User Agreements flow initiates the relevant network request.
2. **DNS routing** — the configured resolver determines where the requested hostname resolves. A DNS answer does not itself return web content.
3. **HTTP delivery** — a compatible web server must answer the Wii's request and provide the expected response, paths, and content types. Upstream hosting configuration includes URL rewriting/handler behavior.
4. **Browser-side exploit content** — the served page uses browser behavior associated with the documented vulnerability. This is distinct from DNS and ordinary page hosting.
5. **Loader and payload** — upstream build tooling packages a Wii-compatible loader and payload. This is a separate build and compatibility concern.

This separation is the central lesson for Wii DNSploit: resolver, HTTP host, browser entry content, and payload/loader must be designed and validated as distinct components.

## Upstream files worth understanding

| Upstream path | Research purpose |
|---|---|
| `index.html` | User-facing web entry page and browser-side behavior |
| `create.sh` | Reproducible packaging/build orchestration |
| `htaccess_handler`, `htaccess_redirect` | Expected URL routing and server behavior |
| `chain_builder.c`, `multi_tool.c` | Build-time chain/payload support |
| `loader/` | Wii PowerPC loader source and build configuration |
| `payload/` | Payload packaging/build support |

The upstream source is mirrored under `vendor/str2hax/` in this repository. Keep upstream material clearly separated from Wii DNSploit-authored code and preserve its license and attribution.

## What our existing tests prove — and do not prove

Our successful Wii Connection Test and NextDNS logs prove that the Wii can generate DNS requests that reach the configured NextDNS profile. They do **not** prove that:
- the User Agreements flow requests the hostname/path expected by str2hax;
- a DNS rewrite can deliver the correct HTTP response;
- the web host supports the required routing behavior;
- the browser-side vulnerability is reachable on this Wii/system-menu configuration;
- a loader or payload can execute successfully.

NextDNS rewrites only affect name resolution. They do not host HTTP content, reproduce server rewrite rules, or bypass HTTPS certificate validation.

## Wii DNSploit design implications

- Keep the existing local resolver prototype independent of the upstream exploit implementation.
- Treat DNS routing and HTTP hosting as separate services with separate tests.
- Start with a controlled test hostname and harmless HTTP response; do not redirect Nintendo production services during experiments.
- Record the exact hostname, request path, response status, headers, and content type observed from the Wii before assessing compatibility.
- Do not assume that a generic static host can replace the upstream server behavior; verify URL routing and legacy-client compatibility first.
- Keep the user's existing working Wii network configuration intact. Do not require unrelated Xbox DNS changes for Wii research.
- Because Homebrew Channel is already installed, str2hax is a reference for the network/browser delivery architecture, not a necessary HBC installation step.

## Compatibility and evidence status

**Confirmed in our environment:** Wii Connection Test succeeds; Wii DNS requests are visible in the selected NextDNS profile.

**Not yet confirmed:** the exact User Agreements request sequence, a compatible HTTP response from our own host, exploit compatibility on the user's Wii, or successful payload execution.

The upstream repository dates from 2018–2019. Its age is a reason to verify assumptions against current network behavior and the target console, not a reason to assume it is incompatible.

## Licensing and provenance

The upstream repository is GPL-3.0. The mirrored upstream license is retained at `vendor/str2hax/LICENSE`. Some individual source files may contain their own notices; inspect those notices before modifying or redistributing individual components. Preserve attribution and comply with the applicable license terms. Do not treat the upstream source as public-domain code.

## Research conclusion

str2hax is now a primary architectural reference for Wii DNSploit. The immediate research priority is to characterize the Wii's User Agreements network request and the HTTP behavior it expects, while keeping DNS, hosting, and payload questions separate. No exploit execution or compatibility result should be claimed until independently tested and recorded.
