# Controlled HTTP Delivery Test Plan

**Status:** Marker page prepared; hosting provider not yet selected; no custom HTTP delivery has been tested on the Wii.

## Prepared marker page

The harmless page is committed at [`http-test/index.html`](../http-test/index.html). It contains only a title, a visible marker, and static text. The file is not yet a working HTTP endpoint; it must be served by a provider that permits plain HTTP without forcing an HTTPS redirect.

## Hosting compatibility finding

Render's documented web-service behavior redirects inbound HTTP to HTTPS, and Render static sites also automatically redirect HTTP to HTTPS. Therefore, neither Render free hosting option meets this test's plain-HTTP requirement. Do not deploy this test there and mistake an HTTPS redirect for a successful HTTP delivery test. GitHub Pages and HTTPS-only edge endpoints likewise do not establish the required plain-HTTP behavior.

**Current blocker:** identify a free, publicly reachable host that serves the marker page on TCP port 80 without redirecting to HTTPS, and provides a stable address suitable for a single test-host DNS rewrite. No provider has been verified yet.

## Goal

Verify that the Wii can request a harmless page from a controlled test hostname over plain HTTP. Keep this separate from Nintendo's production EULA service and separate from any exploit or payload testing.

## Current baseline (user-reported)

- The Wii's User Agreements screen requested `cfh.wapp.wii.com`; the hostname appeared in the selected NextDNS profile's logs.
- The User Agreements page loaded normally.
- The DNS query type and allow/rewrite status were not available from the log view.
- This establishes a useful baseline observation, not an HTTP packet capture and not evidence of exploit execution.

## Required architecture

1. **Controlled hostname:** use a hostname owned/controlled by the project, never a Nintendo production hostname.
2. **DNS test route:** use a single explicit A-record rewrite for that controlled hostname only, after the HTTP host is ready. Do not operate an open recursive resolver.
3. **HTTP host:** serve plain HTTP on TCP port 80, support arbitrary expected test paths, and return a small static response. A static GitHub Pages site or HTTPS-only endpoint is not sufficient evidence of plain-HTTP compatibility.
4. **Harmless response:** return a minimal HTML page with a recognizable title and body. Do not include exploit code, obfuscated scripts, binary payloads, redirects, or user tracking.
5. **Evidence:** record the request hostname/path, timestamp, HTTP status, response headers, content type, and whether the Wii displays the marker page.

## Test sequence

- Confirm the host serves the marker page over ordinary HTTP from a separate browser before changing Wii DNS.
- Confirm the host's address and that TCP port 80 is reachable.
- Add only the controlled test hostname to the test DNS profile; leave Nintendo domains unchanged.
- Perform one controlled Wii request only after the exact test URL and path are known.
- Remove the test rewrite after the observation and document the result.

## Pass criteria

A pass requires the Wii to display the recognizable marker page and the host to log the matching request path. A DNS log entry alone is not an HTTP pass. A page load alone without a matching host log is not enough to attribute the request.

## Safety and scope

- Never rewrite `cfh.wapp.wii.com` during baseline observation.
- Never redirect Nintendo production services as part of this harmless-host test.
- Do not infer the console's region/language from the example `049/en.html`; verify the configured values independently if they become necessary.
- DNS routing does not host content, bypass HTTPS validation, or provide code execution.
- This plan tests network delivery only. It does not implement or validate an exploit.
