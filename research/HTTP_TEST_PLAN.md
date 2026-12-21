# Controlled HTTP Delivery Test Plan

**Status:** Marker page prepared; hosting candidates researched but none verified end-to-end; no custom HTTP delivery has been tested on the Wii.

## Prepared marker page

The harmless page is committed at [`http-test/index.html`](../http-test/index.html). It contains only a title, a visible marker, and static text. The file is not yet a working HTTP endpoint; it must be served by a provider that permits plain HTTP without forcing an HTTPS redirect.

## Hosting compatibility findings

The required test has **two independent hosting requirements**:

1. The endpoint must accept inbound plain HTTP on TCP port 80 and return the page without redirecting to HTTPS.
2. After a DNS rewrite, it must serve the request even though the HTTP `Host` header remains the original test hostname. A provider that only routes requests for its assigned subdomain may return its own default page or an error.

| Candidate | What public documentation confirms | Why it is not verified for this test |
|---|---|---|
| Render | Free static sites and web services; inbound HTTP is redirected to HTTPS. | Rejected: cannot prove plain-HTTP delivery. |
| HOKAS | Free browser file manager/terminal, GitHub deployment, static and app hosting, free subdomain. | No documented guarantee of plain HTTP on port 80, a stable public IPv4, or catch-all handling of an unrelated Host header. Candidate only. |
| Simafri Free VPS | Root-access VPS, public IPv6, websites served over shared IPv4 on HTTP and HTTPS. | Requires a domain name and routes website traffic through its own frontend; not shown to accept the Wii's unrelated Host header. Not a fit as documented. |
| GratisVPS | Advertises a one-year free KVM VPS, root access, shared IPv4/IPv6, 5 TB monthly traffic, and email-only signup. | Shared IPv4 port mapping and public inbound port 80 are not specified clearly; arbitrary Host-header behavior is unverified. Do not treat the marketing page as proof. |
| VPSFree.io | Free NAT VPS with shared IPv4 and a separate IPv6 address on supported plans. | **Rejected for this IPv4 test:** its own FAQ says ports 80 and 443 are reserved on the shared IPv4; those ports are available only on its IPv6 address or behind Cloudflare/tunnel. Free servers last 10 days, require sponsor steps to renew, and have no uptime guarantee. |
| NearlyFreeSpeech.NET | Documents legacy HTTP support. | Does not provide per-site static IPv4 addresses; no verified path for receiving an unrelated Host header after an A rewrite. |
| InfinityFree | Free hosting, free provider-issued subdomains, browser file manager, and shared web hosting. Its support forum explicitly says HTTPS is not automatically enforced; site owners add their own redirect rules. | **Best current candidate, not yet hardware-verified.** Use the provider-issued subdomain as the exact rewritten hostname so the HTTP Host header matches the configured virtual host. The account dashboard provides a Website IP, but direct-IP browsing is not supported because the address is shared. Verify that the assigned Website IP accepts port 80 and serves the subdomain when that hostname is sent in the Host header. |

Sources:
- [Render hosting](https://render.com/docs/web-services) and [Render static sites](https://render.com/docs/static-sites)
- [HOKAS free hosting](https://hokas.net/free-hosting) and [HOKAS static hosting](https://hokas.net/free-static-website-hosting)
- [Simafri Free VPS](https://www.simafri.com/sg/free-vps/)
- [GratisVPS](https://gratisvps.net/)
- [VPSFree.io free VPS](https://vpsfree.io/), [NAT VPS port limitations](https://vpsfree.io/blog/what-is-nat-vps), and [Terms of Service](https://vpsfree.io/terms)
- [NearlyFreeSpeech.NET FAQ](https://www.nearlyfreespeech.net/help/faq)
- [InfinityFree free hosting and subdomains](https://www.infinityfree.com/)
- [InfinityFree: HTTPS is not automatically enforced](https://forum.infinityfree.com/t/changes-to-ssl-for-free-subdomains/110169)
- [InfinityFree: find the Website IP and configure a domain](https://forum.infinityfree.com/t/how-to-point-your-domain-to-infinityfree-from-other-nameservers/97235)
- [InfinityFree: shared IPs require the domain Host header](https://forum.infinityfree.com/t/assigned-ip-address-fails-to-bring-up-my-site/74775)

**Current best candidate: InfinityFree.** Its free subdomain can provide the hostname that the shared web server expects in the HTTP Host header, and the provider says HTTPS is not automatically enforced. The remaining verification is account-specific: obtain the assigned Website IP, then test `http://<chosen-subdomain>/<marker-path>` and confirm the server returns the marker page without a redirect. Also confirm that rewriting that exact subdomain to the Website IP preserves the correct virtual-host response. VPSFree.io is ruled out because its shared IPv4 reserves ports 80 and 443. Do not change Wii DNS until the exact endpoint passes these checks.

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
3. **HTTP host:** serve plain HTTP on TCP port 80, support the expected request path, and return a small static response. A static host that only routes its own subdomain is not sufficient unless the exact Host-header behavior is verified.
4. **Harmless response:** return a minimal HTML page with a recognizable title and body. Do not include exploit code, obfuscated scripts, binary payloads, redirects, or user tracking.
5. **Evidence:** record the request hostname/path, timestamp, HTTP status, response headers, content type, and whether the Wii displays the marker page.

## Test sequence

- Confirm the host serves the marker page over ordinary HTTP from a separate browser before changing Wii DNS.
- Confirm the host's address and that TCP port 80 is reachable.
- Send a test request with the exact expected Host header and path; verify the response body is the marker page.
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
