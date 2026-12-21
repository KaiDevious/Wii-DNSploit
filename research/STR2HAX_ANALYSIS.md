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


## Confirmed EULA request format

WiiBrew documents the EULA web resource as:

`http://cfh.wapp.wii.com/eula/XXX/YY.html`

- Hostname: `cfh.wapp.wii.com`
- Scheme: plain HTTP
- `XXX`: Nintendo-assigned country code stored in the Wii's regional configuration.
- `YY`: ISO language code.
- Example only: `049/en.html` is the United States / English page. Do not assume this path for a console until its configured country and language are checked.
- The EULA interface expects the returned document title to be `End User License Agreement`.

References:
- WiiBrew, EULA resource format, country/language mapping, and required title: https://wiibrew.org/wiki/EULA
- WiiBrew, str2hax architecture and DNS redirection explanation: https://wiibrew.org/wiki/Str2hax

This is published reference behavior, not yet a packet capture from our own Wii.

## Next controlled observation

1. Preserve the Wii's current working network configuration; do not change unrelated devices.
2. Before opening User Agreements, note the current time in the NextDNS log.
3. Open the Wii's User Agreements screen and advance to the agreement display.
4. Inspect only the new DNS events for `cfh.wapp.wii.com`; record timestamp, query type, and whether the event was allowed or rewritten. Do not share unrelated device queries or profile credentials.
5. If the hostname appears, that confirms the Wii requested the documented host at DNS level. It does not prove the HTTP response was received or that the exploit ran.
6. If it does not appear, repeat once after checking the log time window and whether the EULA screen actually attempted to load. Record the absence as an observation, not proof that the host is unused.

Do not create a rewrite for Nintendo's production EULA hostname as part of this observation. First establish the actual request and console region/language. Keep any later HTTP-host test on a controlled hostname and harmless page.


## Source-level EULA replacement behavior (2026-12-20)

The vendored source confirms that str2hax replaces the **web document shown inside the EULA viewer**; it does not rewrite the Wii's stored agreement, modify System Menu files, or change the console's accepted-agreement state.

### Request routing

- `vendor/str2hax/htaccess_redirect` rewrites requests matching `/eula/(country)/(language)` to `/haxs/(language)`.
- The country component is used to match the request pattern but is not passed into the replacement path.
- `vendor/str2hax/htaccess_handler` routes missing files in the replacement directory to its `index.html` handler and configures HTML files for the hosting provider's PHP handler.
- `vendor/str2hax/create.sh` assembles the replacement directory with the generated HTML, `payload.png`, and `rd.png`, then packages it as `site.zip`.

### What the Wii-facing HTML does

The source `index.html`:

- Sets the document title to exactly `End User License Agreement`, matching the title expected by the Wii EULA interface.
- Displays a waiting message and the `rd.png` graphic.
- Loads `payload.png` as a hidden image and starts its browser-side routine from the image-load callback.
- Contains generated JavaScript input inserted by the build process; it is not a normal legal-agreement document.

The browser-side code is exploit-specific. For this project, record its existence and role without treating a successful HTML load as evidence that memory corruption, a loader, or a payload executed.

### Practical interpretation

The apparent EULA change is therefore a **server-side content substitution**: the Wii still opens its normal User Agreements interface and requests the normal EULA URL, while the server's rewrite rules return a different HTML document with the expected title. The DNS resolver alone cannot perform this substitution; the HTTP server must receive the original Host header, apply the path rewrite, and serve the replacement document and its referenced assets.

### Evidence boundary

This behavior is confirmed by source inspection of the vendored files:

- `vendor/str2hax/index.html`
- `vendor/str2hax/htaccess_redirect`
- `vendor/str2hax/htaccess_handler`
- `vendor/str2hax/create.sh`

It does not establish that Wii DNSploit currently has a compatible host, that the user's Wii received a replacement page, or that the exploit works on the user's console. The current Cloudflare Workers and AwardSpace Host-header tests both failed to provide the required original-host routing. Keep the Wii's DNS unchanged until a controlled, harmless host test passes.
