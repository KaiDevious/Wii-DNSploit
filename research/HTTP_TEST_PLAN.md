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
| HOKAS | Free browser file manager/terminal, GitHub deployment, static and app hosting, free subdomain. | **Deprioritized:** its public homepage returned a 'Please wait while your request is being verified' interstitial in research access, conflicting with the user's preference to avoid Cloudflare-style verification. Also no documented plain-HTTP/80 or stable IPv4 guarantee. |
| Simafri Free VPS | Root-access VPS, public IPv6, websites served over shared IPv4 on HTTP and HTTPS. | Requires a domain name and routes website traffic through its own frontend; not shown to accept the Wii's unrelated Host header. Not a fit as documented. |
| GratisVPS | Advertises a one-year free KVM VPS, root access, shared IPv4/IPv6, 5 TB monthly traffic, and email-only signup. | Shared IPv4 port mapping and public inbound port 80 are not specified clearly; arbitrary Host-header behavior is unverified. Do not treat the marketing page as proof. |
| VPSFree.io | Free NAT VPS with shared IPv4 and a separate IPv6 address on supported plans. | **Rejected for this IPv4 test:** its own FAQ says ports 80 and 443 are reserved on the shared IPv4; those ports are available only on its IPv6 address or behind Cloudflare/tunnel. Free servers last 10 days, require sponsor steps to renew, and have no uptime guarantee. |
| NearlyFreeSpeech.NET | Documents legacy HTTP support. | Does not provide per-site static IPv4 addresses; no verified path for receiving an unrelated Host header after an A rewrite. |
| InfinityFree | Free hosting, free provider-issued subdomains, browser file manager, and shared web hosting. Its support forum explicitly says HTTPS is not automatically enforced; site owners add their own redirect rules. | **Deprioritized:** user's signup attempt hit Cloudflare verification they could not complete. |
| x10Hosting | Free shared hosting, free subdomains, browser file manager/DirectAdmin, and no credit card. Historical support documentation says free accounts use plain HTTP and do not include SSL, which avoids forced HTTPS for that older setup. | **Best next candidate, still unverified on its current platform.** Recent user reports show Imunify360 can present a JavaScript verification interstitial, so test for that. Current signup CAPTCHA type is unknown. Verify current free-tier HTTP/80, Website IP, exact Host-header routing, and whether the marker page loads without a challenge before any Wii DNS change. |
| ByetHost | Free hosting, free subdomains, browser file manager, image-based security-code signup, no card advertised. | **Deprioritized for Wii delivery:** a recent forum report identifies a `testcookie-nginx-module` gate requiring JavaScript and cookies on first page load. That is a likely incompatibility with the Wii EULA browser. HTTP/80 and Host-header behavior also remain unverified. |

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
- [ByetHost signup form](https://byet.host/signup.php)
- [ByetHost free hosting plan](https://byet.host/free-hosting/)
- [ByetHost forum discussion of JavaScript/cookie anti-bot checks](https://www.byet.net/index.php?/topic/108800-byethost-free-hosting-%E2%80%93-pinterestbot-and-googlebot-crawler-access/)
- [x10Hosting free plan](https://www.x10hosting.com/)
- [x10Hosting forum: free accounts use HTTP; HTTPS unavailable](https://community.x10hosting.com/threads/resolved-how-to-update-my-wordpress-sites-to-using-https.208509/)
- [x10Hosting forum: Imunify360 verification interstitial](https://community.x10hosting.com/threads/whitelist-imunify360.214208/)

**Current best next candidate: x10Hosting.** Its free plan advertises provider-issued subdomains, Apache 2.4 with `.htaccess`, browser control panel, and no credit card. Its site mentions Cloudflare CDN as a benefit/integration, but available documentation does not establish that Cloudflare is mandatory; do not enable any Cloudflare integration. Signup CAPTCHA and the exact HTTP delivery requirements remain unverified, so this is not yet a confirmed host. x10Hosting is temporarily unavailable because its signup page reports scheduled maintenance. GoogieHost is rejected because it explicitly advertises Cloudflare protection in front of hosted sites and its signup guide requests a real name and address plus manual review. ByetHost is deprioritized because its free hosting has a reported JavaScript/cookie testcookie gate. HOKAS is deprioritized after its public homepage returned a verification interstitial during research. InfinityFree is deprioritized because the user's signup attempt encountered Cloudflare verification. For AeonFree, confirm the signup challenge type, obtain the Website IP, and verify plain HTTP on TCP/80, no redirect, correct Host-header routing, and no challenge before changing Wii DNS. VPSFree.io remains ruled out because its shared IPv4 reserves ports 80 and 443. Do not change Wii DNS until the exact endpoint passes these checks.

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


## Cloudflare Workers HTTP ingress review (2026-12-20)

Cloudflare's current Workers documentation distinguishes ordinary Workers from Pages: Workers can receive HTTP and HTTPS requests, while Pages deployments may enforce HTTPS. The project's `workers.dev` endpoint is therefore worth testing over plain HTTP as a transport check, but it is **not by itself a solution to the original Host-header requirement**.

A DNS A-record rewrite changes the destination IP, not the HTTP `Host` header. A Wii request to a rewritten hostname still carries that original hostname. Cloudflare documents `workers.dev` as a route for the Worker-assigned `<worker>.<account>.workers.dev` hostname; custom domains and route patterns are attached to zones the account controls. The project does not control `wapp.wii.com`, so it cannot attach a Worker route for `cfh.wapp.wii.com`. Sending that Host header to a workers.dev edge IP is not proven to invoke this Worker and must not be treated as a working proxy.

Sources:
- https://developers.cloudflare.com/workers/reference/protocols/
- https://developers.cloudflare.com/workers/configuration/routing/workers-dev/
- https://developers.cloudflare.com/workers/configuration/routing/
- https://github.com/sveltejs/kit/issues/15446 (reported distinction between Pages HTTP redirect and Workers HTTP handling)

**Decision:** Do not change Wii DNS and do not deploy a proxy assumption based on workers.dev. A viable next host must provide a public IPv4 listener on TCP/80 that accepts the project's test Host header and can either serve the static marker directly or run a small, allowlisted reverse proxy to AwardSpace. A generic public/open proxy is not acceptable. Test exact Host-header routing before any Wii-side change.

## Verified provider tests (2026-12-20)

The following tests were run against the exact Host-header behavior needed for the project. Both failed; neither endpoint is suitable for Wii EULA delivery.

| Provider | Ordinary HTTP to provider hostname | Request with unrelated Host header | Result |
|---|---|---|---|
| Cloudflare Worker (wii-dnsploit.kssteele87.workers.dev) | HTTP 200; marker found; no redirect. | Host: cfh.wapp.wii.com returned HTTP 409, Cloudflare error 1001; marker absent. | **Fails original-host routing.** |
| AwardSpace (kaideviouswiisploit.scienceontheweb.net, 185.176.43.102) | User confirmed the marker page and root page load over HTTP on the provider hostname. | Request to the same IP with Host: cfh.wapp.wii.com returned Apache HTTP 404. | **Fails original-host routing.** |

Evidence:
- Cloudflare Worker workflow run: https://github.com/KaiDevious/Wii-DNSploit/actions/runs/50736006423
- AwardSpace Host-header workflow commit: c755bce96d21df58ed2cfc711ec761bb92c94a73
- AwardSpace marker page was manually verified by the user at http://kaideviouswiisploit.scienceontheweb.net/http-test.html.

**Decision:** Retire both as candidates for this specific routing requirement. Do not repeat the same tests, do not purchase AwardSpace DNS features, and do not change the Wii's DNS. The remaining research question is whether a free, public IPv4 HTTP endpoint can be configured to accept a controlled arbitrary Host header without becoming an open proxy. Any proxy must have a strict allowlist and must only serve the project's harmless static test content.


## Additional free VPS candidates reviewed (2026-12-20)

| Provider | Published free-tier details | Assessment for this project |
|---|---|---|
| Simafri Free VPS | No card; root access; public IPv6; IPv4 websites are delivered through the provider's front end under the customer's own domain. | Not a match for arbitrary original Host routing: the public IPv4 front end is documented as serving websites under the supplied domain, not as a raw public IPv4 listener accepting arbitrary Host values. Also requires a domain and TXT ownership proof for domains not purchased there. |
| GratisVPS | Advertises 2 vCPU, 2 GB RAM, 40 GB NVMe, one year free, shared IPv4/IPv6, email-only signup. | **Do not prioritize signup.** Public material does not document port forwarding or whether TCP/80 can be allocated on the shared IPv4. Trustpilot currently shows 1.8/5 from 18 reviews, with 94% one-star reviews; some recent reviews allege account blocking during activation. Reviews are user-generated and not proof, but the risk plus missing network details makes this a poor next step. |
| TheUltraHost free student VPS | Advertises KVM/root, IPv6 /64, 20 forwarded IPv4 ports, 1 GB RAM, and 250 GB/month. Requires student verification by academic email or student ID; keep-alive every 30 days. Its published acceptable-use summary prohibits public proxies. | Not a fit to pursue without student eligibility and clarification of whether a forwarded port can specifically use external TCP/80. Its no-public-proxy rule also rules out using it as a general-purpose forwarding proxy. A direct static marker server might be distinct from a proxy, but the port mapping and policy must be confirmed first. |

Sources:
- Simafri offer and IPv4 front-end architecture: https://www.simafri.com/en/free-vps/
- GratisVPS offer and shared IP specifications: https://gratisvps.net/
- GratisVPS customer-review snapshot (unverified user reviews): https://www.trustpilot.com/review/gratisvps.net
- TheUltraHost free VPS terms and network limits: https://theultrahost.com/free-vps
- TheUltraHost student verification: https://theultrahost.com/students

**Current conclusion:** No researched free provider is presently verified to give this project an IPv4 TCP/80 listener that accepts the original Host header. Do not sign up for GratisVPS or TheUltraHost just to test an unverified assumption. The next useful step is to identify a provider with explicit port-forwarding documentation for external TCP/80, or a legitimate free IPv4 VM with unrestricted inbound web ports; then test with a harmless, fixed-response virtual host (not a general-purpose proxy). Keep Wii DNS unchanged.


## NAT VPS and domain-proxy checks (2026-12-20)

Two additional providers were checked against the exact requirement:

| Provider | Verified network design | Decision |
|---|---|---|
| VPSFree.io | Its own documentation says shared IPv4 ports 80 and 443 belong to the host; free VPS gets 20 assigned ports, but not public IPv4 TCP/80. | Rejected for this test. |
| 1Free.eu | Shared IPv4 NAT with 3-15 assigned forwarded ports. Public HTTP/HTTPS is delivered through a host reverse proxy only after attaching a domain in its panel; that proxy terminates HTTPS and forwards to the VPS. The free trial is 30 days, but outside Europe card verification is required; ongoing plans are paid. | Rejected for current constraints: not a lasting free/no-card service for a US signup, and the domain proxy is not a raw arbitrary-Host TCP/80 listener. |

The 1Free.eu proxy documentation does say it forwards the original `Host` header to the configured VPS backend, but only for a domain explicitly registered in its control panel. It cannot be configured for Nintendo's `cfh.wapp.wii.com`, which the project does not own. The proxy also provisions TLS, so its behavior must not be assumed equivalent to an unencrypted end-to-end HTTP origin.

Sources:
- VPSFree NAT/port limitation: https://vpsfree.io/blog/what-is-nat-vps
- 1Free.eu VPS network and trial terms: https://1free.eu/en/vps
- 1Free.eu HTTP/HTTPS domain proxy behavior: https://1free.eu/en/faq/kategoria/vps/jak-podlaczyc-wlasna-domene-lub-subdomene-do-vps-proxy-httphttps
- 1Free.eu forwarded ports: https://1free.eu/en/faq/kategoria/vps/czym-sa-przekierowane-porty-nat-w-vps-i-jak-je-wykorzystac

**Decision:** These findings do not produce a suitable host. Continue to leave Wii DNS unchanged. The viable-host checklist remains: stable public IPv4 TCP/80, plain HTTP without forced HTTPS, catch-all handling for the controlled test Host header, no JavaScript/cookie challenge, and no signup payment or card requirement.


## Public tunnel and Always Free cloud review (2026-12-20)

| Service | What its own documentation says | Decision |
|---|---|---|
| Oracle Cloud Always Free | Always Free compute includes public-IP-capable VM shapes and free network resources, but Oracle requires a credit/debit card for identity verification and may place a temporary authorization hold. | Technically the strongest route to a self-managed HTTP server, but **not no-card**. Do not sign up unless the user explicitly accepts card verification and the account terms. |
| Port Buddy | Free HTTP tunnel, no card, but requires installing its CLI and linking an API token. The public endpoint is HTTPS with TLS terminated at its edge; raw TCP tunnels cost extra. | Not compatible with the target's plain-HTTP requirement and user's browser-only/no-download workflow. |
| Pinggy | Free HTTP tunnels terminate TLS at Pinggy and issue an HTTPS URL; raw TCP tunnel is available, but requires a client CLI and the free tunnel has a 60-minute timeout/random URL. | Not a fit: HTTPS termination is not plain HTTP, raw TCP availability does not provide a stable free public TCP/80 listener, and it requires a local CLI host. |

Sources:
- Oracle Free Tier compute/network resources and card-verification FAQ: https://docs.oracle.com/en-us/iaas/Content/FreeTier/freetier_topic-Always_Free_Resources.htm and https://www.oracle.com/cloud/free/
- Port Buddy free plan and TLS termination: https://portbuddy.dev/
- Pinggy tunnel topology and free-plan limits: https://pinggy.io/

**Updated conclusion:** The technically plausible options found so far each violate at least one hard constraint: Oracle needs card verification; tunnel services terminate TLS or require a CLI and do not provide the required plain-HTTP endpoint; shared-hosting providers tested so far reject the unrelated Host header. There is currently no verified free, no-card, browser-only host meeting the exact IPv4 TCP/80 + arbitrary controlled Host-header requirement. Keep Wii DNS unchanged; do not substitute an HTTPS tunnel or infer success from an ordinary provider-hostname test.


## Further no-card dedicated IPv4 claims reviewed (2026-12-20)

Two sites advertise free dedicated-IPv4 VPS offers, but neither is safe to recommend as the next signup:

| Provider | Public claims | Independent checks / decision |
|---|---|---|
| AlaVPS | Current pages conflict: one says free with no payment information, another says a promotional free period of 1–3 months and elsewhere says card verification. It advertises dedicated IPv4 and root access. | Trustpilot currently shows 1.8/5 from 15 reviews, with 93% one-star ratings; recent reviewers allege long-pending orders and poor support. Scamadviser notes limited popularity/backlinks and hidden WHOIS. User reviews and automated reputation checks are not conclusive, but combined with contradictory terms this is not a safe recommendation. |
| FreeVPS.edu.pl | Claims permanent free KVM with dedicated IPv4 and root access. | Its documentation says eligibility is limited to students with .edu email or developers with an open-source project, and approval is manual. Trustpilot currently shows 2.0/5 from 12 reviews, 92% one-star; a public community report describes a pending activation and says card verification was requested despite the no-card claim. Do not submit personal details or payment information based only on the marketing claims. |

Sources:
- AlaVPS offer pages: https://alavps.com/vps.html and https://alavps.com/
- AlaVPS Trustpilot snapshot: https://www.trustpilot.com/review/alavps.com
- AlaVPS automated reputation check: https://www.scamadviser.com/check-website/alavps.com
- FreeVPS.edu.pl eligibility and approval docs: https://freevps.edu.pl/documentation.php
- FreeVPS.edu.pl Trustpilot snapshot: https://www.trustpilot.com/review/freevps.edu.pl
- Community report of pending activation/card verification: https://lemmy.world/post/44610080

**Conclusion:** These marketing offers do not establish a trustworthy, provisionable free dedicated-IPv4 server. Do not use them as a shortcut. The project still has no verified provider satisfying no-card signup, stable public IPv4, inbound TCP/80, and direct handling of the original Host header. Keep the Wii DNS unchanged.


## Clarification: arbitrary Host header on a self-managed server (2026-12-20)

The Host-header requirement is simpler on a raw VPS than on shared hosting or a provider-managed reverse proxy. An ordinary HTTP/1.1 request includes the requested hostname in its `Host` header. On a self-managed Apache server, the first/default virtual host for the listening IP:port receives requests whose Host value does not match any configured named virtual host. Apache documents this default-vhost behavior explicitly.

This means a raw VPS does **not** need to own or register `wapp.wii.com`, and it does not need a special proxy. It only needs to receive the connection on public TCP/80 and serve one fixed harmless page from its default virtual host. The Host header is not an obstacle if the server is under our control. The hard gate is network reachability: an assigned shared-NAT port such as 20000 cannot substitute for external TCP/80 because the Wii will connect to port 80.

GratisVPS is now the only previously identified no-card VPS candidate worth a *documentation-only* follow-up: its current offer says shared IPv4/IPv6 and KVM/root, but the public offer does not state whether external TCP/80 is forwarded to a guest port. Do not create an account until that specific question is answered by its documentation/support. If its port map cannot reserve external TCP/80, reject it.

For a later authorized test on a suitable raw VPS, configure a default virtual host that serves only the static marker directory and logs requests. Do not configure a forward proxy, dynamic URL fetcher, or relay. Validate from an external runner using an explicit Host header and a fixed path before changing any Wii DNS setting.

Sources:
- HTTP Host header semantics (MDN): https://developer.mozilla.org/en-US/docs/Web/HTTP/Reference/Headers/Host
- Apache default virtual host selection: https://httpd.apache.org/docs/current/en/vhosts/examples.html
- GratisVPS current free-tier network description (shared IPv4/IPv6, no external port map details): https://gratisvps.net/

**Decision:** Focus remaining provider research on explicit inbound public TCP/80 port mapping for a raw VPS. Do not keep treating arbitrary Host-header routing as a separate provider feature when we control the HTTP server. No provider has yet passed the external TCP/80 test; Wii DNS remains unchanged.


## Additional NAT VPS check: NatBox (2026-12-20)

NatBox's official documentation confirms its free one-month trial has 256 MB RAM, five forwarded IPv4 ports, and a routed /80 IPv6 block. The trial is currently sold out. More importantly, NatBox explicitly reserves shared IPv4 ports 80 and 443 for domain-based routing: customers must attach and verify a domain in the panel. Other assigned IPv4 ports are forwarded as the same port number to the container. Thus the free trial cannot receive an arbitrary HTTP request on shared IPv4 TCP/80 without a registered domain route, and the IPv6 address is not useful for an IPv4-only Wii DNS A-record test.

The paid NatBox Nano plan starts at $1/month and also uses domain routing for ports 80/443; it does not remove this requirement. Do not pay for it for this project.

Sources:
- Free trial specifications and sold-out status: https://my.natbox.io/products/nat-vps/free-trial
- Provider explanation of shared ports and domain routing: https://natbox.io/how-it-works
- Provider FAQ on attaching and verifying a domain: https://natbox.io/faq
- Paid plans and port details: https://my.natbox.io/products/nat-vps

**Decision:** NatBox is rejected for the original-host IPv4 TCP/80 test. It is useful as a learning VPS, but not as the required Wii HTTP endpoint. GratisVPS remains unverified: its public offer advertises shared IPv4 + IPv6 and root access but does not specify the inbound IPv4 port allocation or whether port 80 is routed by domain. Do not sign up until that exact network question is answered.

**Next research filter:** Require a provider to explicitly document one of:
1. a dedicated public IPv4 with inbound TCP/80 open; or
2. an assigned public IPv4 port 80 forwarded to guest TCP/80 without a domain proxy.
A provider-managed HTTP hostname proxy is insufficient unless the project can register and verify the hostname the Wii actually sends. Keep the Wii DNS unchanged.


## KmerHosting free LXC network verified (2026-12-20)

KmerHosting's current documentation resolves the outstanding question:

- The free LXC VPS has no extra forwarded ports; it receives only a public SSH port.
- HTTP and HTTPS on shared IPv4 ports 80/443 are delivered through a domain added in the provider's Domains tab.
- The free instance has a private IPv4 behind the shared public IPv4; it does not receive a dedicated public IPv4.
- The free VPS currently shows out of stock.
- The offer is $0/no card, but requires sharing a promotional post in three groups/social posts and uploading screenshots; it renews monthly and is deleted seven days after an unrenewed expiry.

This cannot provide direct arbitrary Host-header HTTP on shared IPv4 TCP/80. Its domain proxy is tied to a domain attached in the provider panel, which we do not control for Nintendo's EULA hostname. Reject for this project; do not complete the promotional signup steps.

GratisVPS remains unverified. Its marketing page advertises a one-year KVM instance with shared IPv4/IPv6, root SSH and no card, but does not publish its inbound port map. Its support/documentation must explicitly confirm whether shared IPv4 TCP/80 can be forwarded directly to guest TCP/80 without a provider-managed domain proxy before signup.

Sources:
- KmerHosting free VPS offer, stock status and conditions: https://www.kmerhosting.com/services/free-vps
- KmerHosting LXC networking and port map: https://kmerhosting.com/docs/services/lxc-vps
- KmerHosting LXC server topology: https://kmerhosting.com/docs/services/lxc-vps
- GratisVPS plan specifications: https://gratisvps.net/

**Decision:** KmerHosting is ruled out for the required HTTP listener. The project still has no verified free/no-card endpoint with inbound public IPv4 TCP/80. Keep Wii DNS unchanged.


## GratisVPS inbound HTTP port review (2026-12-20)

The provider's current official pages confirm a one-year free KVM VPS, 2 vCPU, 2 GB RAM, 40 GB NVMe, 5 TB/month, root SSH, shared IPv4 + IPv6, and email-only signup with no card. Its firewall tutorial explicitly tells users who host a website to allow TCP/80 and TCP/443 in UFW. However, this only configures the guest firewall; it does **not** prove that the provider's shared-IPv4 edge forwards inbound public TCP/80 to the guest.

The provider's own free-game-server guide says that several free servers share one public IPv4 and that users reach their servers through a port assigned to the instance. Its plan comparison says the free server shares its network port; it does not publish the assigned port range or a NAT/port-mapping panel specification. Therefore, the key external port-80 requirement remains unanswered. The provider's Terms also state there is no support commitment or uptime guarantee for free servers.

Assessment:
- A root VPS could run Apache/Nginx with a default virtual host, so arbitrary HTTP Host values are technically manageable after the connection reaches it.
- The published information does not confirm external TCP/80 is assigned/forwarded to the guest.
- Do not create an account solely on the assumption that `ufw allow 80/tcp` makes the server reachable from the public internet.
- Before signup, ask the provider whether free-plan shared IPv4 includes inbound TCP/80 forwarded to the guest's TCP/80, or whether all inbound connections use a per-instance assigned high port. Also ask whether the instance has a public IPv6 address that accepts inbound TCP/80, although that would not satisfy the project's IPv4 A-record test.

Sources:
- Free plan network/IP details: https://gratisvps.net/plans.html
- Free game server guide, shared IPv4 and assigned port: https://gratisvps.net/free-game-server.html
- Firewall tutorial (guest firewall only): https://gratisvps.net/manage/knowledgebase/11/Firewall-Rules-You-Should-Add-Immediately.html
- Terms, including no free-tier support commitment: https://gratisvps.net/terms.html

**Decision:** GratisVPS remains an unverified candidate, not a confirmed host. It is more promising than domain-proxy-only hosting because it provides root access, but there is not enough public documentation to justify signup for this specific task. The correct next step is a support clarification on external TCP/80 mapping; if unanswered or unavailable, reject it. Keep Wii DNS unchanged.


## Follow-up: GratisVPS vs public IPv4 port requirements (2026-12-20)

A fresh review of the provider's live plan page confirms the free KVM offer uses **shared IPv4 and IPv6**, not a dedicated public IPv4. It advertises a 1 Gbps shared port and root SSH, but the page still does not publish a per-instance inbound NAT port map or promise external TCP/80 forwarding. Its documentation about opening TCP/80 in UFW applies only to the guest firewall; it cannot create a public NAT mapping that the provider has not assigned.

The distinction is important:
- A self-managed Apache default virtual host can serve any HTTP Host value **after** a connection reaches the guest.
- On shared IPv4/NAT, an inbound packet to public TCP/80 reaches the guest only if the provider routes that port there.
- A provider HTTP/HTTPS domain proxy is not equivalent to direct TCP/80 forwarding and cannot be assumed to preserve the Wii's plain-HTTP request behavior.

Simafri's own technical sheet also confirms its IPv4 website traffic is served through its front end under a domain the customer owns; its public IPv6 is assigned directly to the VPS. This is not a route to receive the Wii's IPv4 A-record request on the raw guest TCP/80 socket.

Sources:
- GratisVPS live plan: https://gratisvps.net/
- GratisVPS firewall tutorial: https://gratisvps.net/manage/knowledgebase/11/Firewall-Rules-You-Should-Add-Immediately.html
- Simafri technical/network details: https://www.simafri.com/en/free-vps/

**Decision:** GratisVPS remains unverified and should not be signed up for until its operator explicitly confirms an inbound shared-IPv4 TCP/80 mapping to the guest. Simafri is rejected for this IPv4 test because its IPv4 front end is domain-based. No newly researched provider meets all constraints. Keep the Wii DNS unchanged.


## Support clarification prepared for GratisVPS (2026-12-20)

The current official GratisVPS plan page now explicitly says the free plan includes **shared IPv4 and IPv6 addresses**. It does not publish a port-forwarding table. The contact page says account/server questions can be submitted through a client-area ticket or by email and that replies usually arrive within a few working days. Do not create an account only to ask this question if the public contact email is usable; if the contact form requires an account, wait for a public answer or reject the candidate rather than signing up speculatively.

Suggested support question (send only if desired):

> Hello, I'm evaluating the free KVM VPS for a small static HTTP test server. Your free plan lists shared IPv4 and IPv6. Does the free plan provide an inbound public IPv4 TCP port 80 mapping directly to the guest's TCP port 80? If not, what exact external TCP port(s) are assigned to each VPS, and can external port 80 be assigned specifically? Is inbound IPv6 TCP port 80 available directly on the guest's public IPv6 address? I need a direct static web server listener, not a provider-managed domain proxy or reverse proxy. Thank you.

Interpretation:
- **Pass for IPv4 plan:** support explicitly confirms external shared-IPv4 TCP/80 is mapped to guest TCP/80.
- **Conditional only:** external high port mapped to guest TCP/80. This can test an ordinary browser URL with an explicit port, but does not meet the Wii EULA request, which uses default HTTP port 80.
- **Not a pass:** only guest firewall configuration, an assigned SSH port, provider domain proxy, or inbound IPv6 only.
- **If no reply:** leave candidate unverified; do not sign up just to discover its port map.

Official references:
- Free plan and shared address types: https://gratisvps.net/
- Contact details and support response expectations: https://gratisvps.net/contact.php
- Client-area ticket instructions: https://gratisvps.net/manage/knowledgebase/6/Understanding-Your-Client-Area.html

**Decision:** No account has been created and no provider has passed the required external IPv4 TCP/80 test. Keep the Wii DNS unchanged until a direct answer and an external marker-page test are available.


## Alternative host candidate: LXI Free Web Hosting (2026-12-20)

LXI is a newly identified shared-hosting candidate, not yet tested:
- Official page advertises a permanently free plan, no credit card, no ads, up to five `.lxi.be` subdomains, 5 GB storage, browser file manager, and EU hosting.
- The provider says email confirmation provisions the web hosting automatically.
- The published page confirms automatic HTTPS certificates, but does **not** say plain HTTP is redirected to HTTPS.
- It does not publish the origin IPv4 address, default-vhost behavior for arbitrary Host headers, or whether its edge network/WAF blocks unusual HTTP Host values.

Assessment: better as a low-friction candidate than another NAT VPS signup, but not a confirmed str2hax-compatible host. Do not assume that its automatic HTTPS means HTTP redirects, or that its shared hosting will accept `Host: cfh.wapp.wii.com`.

Next test, only after a free account/subdomain is provisioned:
1. Upload a harmless static marker page using its browser file manager.
2. Test the assigned subdomain over plain HTTP and confirm status 200 with no HTTPS redirect or browser challenge.
3. Resolve the hostname's A/AAAA/CNAME records and identify whether an edge proxy is in front.
4. Send an external request to the resolved IPv4 address with the synthetic Host header (not the Nintendo production hostname); verify the marker is served.
5. If any check fails, reject it without changing Wii DNS.

Official source: https://lxi.be/en/free-web-hosting

Other new leads were not promoted:
- Free Hosting Hub says websites are delivered through a global network, so direct origin/Host behavior is unknown.
- CpanelFree explicitly advertises Cloudflare/WAF in its stack, making it a poor fit for this test.
- VPSFree.io documents that shared IPv4 ports 80/443 are reserved; its own IPv6 would not satisfy the IPv4 DNS test.


## LXI preflight review (2026-12-20)

Rechecked LXI's current official hosting page and terms before proceeding:
- Free plan remains €0 permanently, no credit card, up to five `lxi.be` subdomains, browser file manager, and email-confirmation provisioning.
- The official page advertises automatic HTTPS, but does not document whether plain HTTP remains available or is redirected.
- The terms require a confirmed email address and define a fair-use traffic policy. No relevant public statement was found about arbitrary Host-header acceptance, origin IP exposure, or custom DNS pointing to the hosting account. The page says domains from other registrars cannot currently be connected directly.
- Therefore LXI is a **candidate for a harmless static-page test only after the user provisions a subdomain**; it is not yet suitable for a Wii DNS test.

Next user-side action: create a free account and reserve a test-only subdomain at https://lxi.be/en/free-web-hosting. Do not buy a domain or select a paid plan. After email confirmation, publish only a harmless static marker page. Then test:
1. `http://YOUR-SUBDOMAIN.lxi.be/marker.txt` returns HTTP 200 without redirect.
2. The response body exactly matches the marker.
3. A request to the resolved IPv4 with a synthetic Host header serves the marker (external test runner).
4. No anti-bot challenge is returned.

Do not use `cfh.wapp.wii.com` in tests. If LXI forces HTTPS, uses an edge proxy that rejects synthetic Host values, or does not expose a usable IPv4 endpoint, reject it. Do not change Wii DNS until all tests pass.


## Same-day backup candidate: GIWS Free VistaPanel (2026-12-20)

GIWS currently advertises a free VistaPanel plan with instant account activation, a free `.babihost.com` subdomain, browser file manager, PHP, full `.htaccess` support, no card, and no ads on hosted sites. Its separate "Free Plus" cPanel offer can take up to 24 hours and requires bringing a domain; **do not choose that plan** for tonight's test.

Official source: https://www.giws.us/free-hosting

Assessment:
- GIWS Free VistaPanel is the best newly identified same-day signup candidate in this search.
- The provider's page does not document forced HTTPS behavior, arbitrary Host-header handling, or the actual assigned IPv4 origin.
- Instant activation is an advertised feature, not a guarantee that the user's account will provision instantly.
- There is an older GIWS guide showing a manual signup workflow and account verification; follow the current checkout carefully and do not enter payment details or choose a paid package.
- The synthetic-host test remains mandatory; successful access to the assigned `.babihost.com` hostname alone is not enough.

Test sequence after provisioning:
1. Publish a plain-text marker through the browser file manager.
2. Confirm the assigned `.babihost.com` URL works on plain HTTP with no redirect or challenge.
3. Resolve its IPv4 and test that IP with a synthetic Host header from an external runner.
4. Reject if the server returns a default error page, HTTPS redirect, bot challenge, or wrong marker.

Other candidates:
- x10Hosting currently states on its live signup page that free signups are unavailable during scheduled maintenance; reject for tonight.
- CWP (`cwpsite.com`) claims no-card free hosting, but its public page identifies the site as built on 2026-12-20 and provides no independent hosting history or HTTP/Host-header guarantees; do not rely on it for a deadline-sensitive test.
- Existing InfinityFree and GoogieHost candidates remain poor fits due to prior verification/interstitial concerns.

No Wii DNS changes until all external HTTP tests pass.


## Replacement for broken GIWS: TinkerHost (2026-12-20)

GIWS reported broken by user; remove it from the active shortlist.

TinkerHost is the next candidate to try:
- Official site advertises automatic activation in minutes, free hosting, free subdomains, no ads injected into hosted sites, and free SSL.
- Free plan supports .htaccess and an online file manager (official free-hosting page).
- Provider documentation explains HTTPS forcing as an optional .htaccess/site configuration rather than stating it is globally mandatory.
- Important limitation: TinkerHost says free subdomains are only for use with TinkerHost free hosting; they cannot be redirected to an external service. This does not itself prove arbitrary Host-header requests will be accepted by its shared-hosting origin.
- Free subdomain SSL auto-renew is documented; HTTP behavior still needs a direct test.

Official sources:
- https://www.tinkerhost.net/
- https://tinkerhost.net/free
- https://community.tinkerhost.net/forum/d/9-how-to-force-traffic-to-https
- https://community.tinkerhost.net/forum/d/322-how-to-redirect-tinkerhost-domain-to-my-vps

Candidate status: **unverified; suitable for quick marker-page testing, not approved for Wii DNS**.

After signup, publish marker.txt using the browser file manager. Test HTTP without following redirects, then resolve the assigned hostname and test its IPv4 with a synthetic Host header from an external runner. If there is an HTTPS redirect, challenge, or unmatched-host error, reject. Never test the production Nintendo hostname or change Wii DNS before all checks pass.

Other alternatives checked:
- x10Hosting remains unavailable for new free signups due to scheduled maintenance.
- AeonFree's own support forum confirms its free-hosting browser-verification system blocks automated/external requests unless JavaScript and cookies work; unsuitable for this Wii compatibility test.
- Pagey can publish static pages instantly, including anonymous uploads, but its public documentation does not establish plain HTTP or arbitrary Host-header behavior; not promoted over TinkerHost for this test.


## Current Cloudflare Worker deployment verification (2026-12-21)

The Worker is now deployed at:

- `https://wii-dnsploit.kssteele89.workers.dev/`
- `https://wii-dnsploit.kssteele89.workers.dev/health`
- `https://wii-dnsploit.kssteele89.workers.dev/http-test/`

GitHub Actions deployment run [50879545859](https://github.com/KaiDevious/Wii-DNSploit/actions/runs/50879545859) completed successfully on commit `e91d9679325daf6b04e062dc093e56ae9206267b`. The Wrangler deployment step and the workflow's `Verify deployed endpoints` step both passed. The earlier failed run was caused by a stale smoke-test hostname (`kssteele87`); PR #2 corrected it to the deployed `kssteele89` hostname.

**What this proves:** Cloudflare accepted the deployment, and the automated checks reached the Worker on its assigned `workers.dev` hostname and validated the expected health and HTTP-test responses.

**What this does not prove:** It does not establish that the Wii can reach the service, that a request sent to an arbitrary/original Host header will route to this Worker, or that the endpoint is compatible with the Wii's HTTP/TLS behavior. The existing unrelated-Host test failure remains valid for the earlier Worker hostname and no new arbitrary-Host test has been run against this deployment. Do not change Wii DNS or redirect Nintendo production hostnames based on this deployment check.

**Next gate:** perform separate transport checks against the new Worker hostname (including plain HTTP behavior), then continue searching for a controlled test hostname and server architecture that can serve the Wii's actual request. Hardware validation is still required.
