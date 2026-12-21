# Shared Hosting Catch-All / Original Host Findings

Date: 2026-12-21

## Objective

## Additional free VPS candidates screened

### AlaVPS — reject; do not sign up

AlaVPS advertises a free VPS with dedicated IPv4 and root access, which superficially appears to fit the network requirement. However, independent reputation and user reports are strongly negative:

- Trustpilot currently shows a 1.8/5 score from 15 reviews, with multiple recent reports that free VPS orders remain pending and support does not respond: https://www.trustpilot.com/review/alavps.com
- ScamAdviser assigns a very low trust score and flags negative reviews: https://www.scamadviser.com/check-website/alavps.com
- Gridinsoft reports a 6/100 trust score and unfavorable review sentiment: https://gridinsoft.com/online-virus-scanner/url/alavps-com
- The provider's own checkout advertises a 120-day beta free VPS, which differs from the broad "free forever" claims on some landing pages: https://manage.alavps.com/index.php?rp=%2Fstore%2Ffree-vps-hosting

Decision: reject. Do not submit personal information or create an account for this project. The claimed dedicated IPv4 and root access are marketing claims, not verified service delivery. No test was performed.

### VPSFree.io — does not meet the current port requirement

Its free tier is a NAT VPS with shared IPv4 and 20 assigned public ports. The provider does not establish that public TCP port 80 is among the assignable ports; the published SSH example uses a high port. Its free instance is time-limited and renewed through a sponsor step. This is not a verified public port-80 endpoint: https://vpsfree.io/linux-vps

Decision: not suitable unless the provider can explicitly confirm that TCP/80 can be allocated and reached from the public internet. Do not assume the 20-port allowance includes port 80.

### Simafri — not suitable for this test

The free VPS is tied to a domain the user owns and verifies, has a public IPv6 address, and serves IPv4 websites through the provider's front end. That is not the same as a raw public IPv4 listener accepting an arbitrary Host header. Its domain ownership requirement also prevents using the Nintendo hostname. https://www.simafri.com/en/free-vps/

Decision: reject for this test.

## Additional provider screening

### KmerHosting Free VPS — not a port-80 solution

Current provider documentation says the free LXC VPS uses a shared public IPv4 address, one assigned TCP port for SSH, the same port number over UDP, and HTTPS website access through its Domains tab. It does not document arbitrary inbound TCP/80 forwarding or plain HTTP on a customer-selected port.

- Documentation: https://kmerhosting.com/docs/services/free-vps

Decision: not suitable unless support confirms public inbound TCP/80 can be assigned directly and does not pass through a hostname-based HTTPS front end.

### VPSFree.io — port 80 still unconfirmed

Current plan documentation says the NAT VPS receives 20 public IPv4 ports and shows SSH on port 20000. It does not say users can request port 80 or choose the assigned port numbers.

- Documentation: https://vpsfree.io/linux-vps

Decision: not suitable for now. The existence of 20 mapped ports does not prove port 80 is among them.

### Apache default-vhost clarification

Apache's documentation confirms that when multiple name-based virtual hosts share an address/port, an unknown Host header is served by the first matching vhost in configuration order. A provider would have to make our account that default vhost or give us control of the server's default-vhost configuration. A generic default website page is not the same as routing unknown Host requests into a customer's document root.

- https://httpd.apache.org/docs/2.4/vhosts/details.html
- https://httpd.apache.org/docs/2.4/vhosts/examples.html

## Tested hosting results

### x10Hosting

Existing user-controlled site and domain pointer were tested using a synthetic HTTP request with:

- destination IP: 198.91.81.15
- Host: cfh.wapp.wii.com
- path: /eula/049/en.html

Result: generic LiteSpeed 404 rather than the user's site. The controlled hostname route works, but the unrelated Nintendo Host header is not mapped to the account.

### AwardSpace

Existing marker site was tested with the same unrelated Host header. Result: Apache 404.

### ByetHost / GoogieHost / other advertised free shared hosts

Their public marketing pages describe free subdomains, custom domains, and SSL. Those features require a domain to be attached/verified and do not establish catch-all handling for an arbitrary unowned Host header. No account was created and no provider claim is treated as proof of catch-all support.

## Tunnel findings

- Serveo: public HTTP works on its assigned hostname and its upstream Host override was observed by the test backend. However, a request routed to Serveo's edge using cfh.wapp.wii.com returned 502. It cannot be used as the required original-host endpoint.
- tunl.online: assigned hostname redirects HTTP to HTTPS; request to the edge IP with Host cfh.wapp.wii.com returned Cloudflare error 1001.
- Hypertunnel: test could not resolve its public endpoint (ENOTFOUND).
- OpenPort / tunel.live / Portmap.io: public TCP port 80 has not been verified; assigned ports are not sufficient.


## New NAT VPS candidates screened (2026-12-21)

### VPSFree.io — explicitly rules out IPv4 port 80

The provider's own NAT VPS explanation says the public IPv4 ports are assigned from a range (example 20100–20119) and explicitly states that ports 80 and 443 are not available on the shared IPv4 because they belong to the host. It says ports 80/443 may be open on the server's own IPv6 address, but this does not solve the Wii test unless the Wii network stack and resolver path can use IPv6 end-to-end; that capability has not been established for this console workflow.

- https://vpsfree.io/blog/what-is-nat-vps
- https://vpsfree.io/terms

Decision: reject for the required public IPv4 TCP/80 route. Do not create an account for this test.

### TheUltraHost free student VPS — not eligible as a general no-verification route; IPv4 port 80 unconfirmed

The free tier requires student verification and supplies IPv6 plus 20 forwarded IPv4 NAT ports, not a dedicated IPv4. The provider does not publish which external port numbers are allocated or confirm that TCP/80 is available. Its acceptable-use page also prohibits public proxies, so do not use it as a generic relay.

- https://theultrahost.com/free-vps
- https://theultrahost.com/students

Decision: reject for now. No account or student ID submission.

### AlaVPS — marketing claims remain unverified

Its current landing page claims a dedicated IPv4 and root access, but those claims do not establish that a service can actually be provisioned or that TCP/80 is reachable. Prior independent reputation checks raised substantial reliability concerns. No account was created and no test was performed.

- https://alavps.com/vps.html

Decision: reject; do not submit personal information.

## Updated conclusion

The latest provider documentation makes the NAT limitation explicit: VPSFree's shared IPv4 reserves ports 80/443 for the host, while TheUltraHost does not disclose its forwarded port numbers. Neither supplies a verified public IPv4 TCP/80 endpoint. The search remains open only for a free provider that explicitly confirms public IPv4 port 80 plus unknown-Host/default-vhost routing.


## Further shared-hosting screening (2026-12-21)

### Endless Hosting — not verified; setup-fee waiver required

The provider advertises a free shared-hosting tier with DirectAdmin, 300 MB storage, subdomains, and 5 GB bandwidth. Its signup page currently says the free plan has a $3 setup fee intended to deter spam, with a waiver application for qualifying users. It does not document a customer-configurable server-wide default virtual host or unknown-Host routing.

- https://theendlessweb.com/

Decision: not a clean $0 signup and not verified for the required Host behavior. Do not sign up unless the fee is explicitly waived and support confirms unknown Host routing first.

### x10Hosting — existing account remains a confirmed negative test

The current public plan offers free subdomains and up to three domains, but the user's actual synthetic request with Host: cfh.wapp.wii.com returned the generic LiteSpeed 404. The provider's current free-plan description does not claim default-vhost control.

- https://www.x10hosting.com/

Decision: do not repeat the test or create another account; the relevant behavior has already been tested and failed.

### Why direct-IP support is not enough

A provider may let a customer access a website using its assigned server IP or a temporary hostname. That does not prove that a request with Host: cfh.wapp.wii.com will be routed to that account. Name-based hosting selects the site using the HTTP Host header, so the server's default virtual-host configuration is the decisive setting.

- MDN Host header explanation: https://developer.mozilla.org/en-US/docs/Web/HTTP/Reference/Headers/Host
- Apache default-vhost behavior: https://httpd.apache.org/docs/current/en/vhosts/examples.html



## Additional shared-host candidate: Hostveil (2026-12-21)

Hostveil advertises a $0 shared plan with one hosted domain, FTP/file-manager access, 1 GB storage, and 5 GB monthly traffic. Its public plan page does not describe a server-level default virtual host, arbitrary Host-header routing, or the ability to assign the account as the default site for an IPv4 listener.

- https://hostveil.com/free-web-hosting.html

Decision: not verified and not worth creating an account for yet. The "one hosted domain" feature is normal domain-based hosting and does not answer the catch-all requirement. It could only be reconsidered if support explicitly confirms that requests for an unattached hostname on the shared IPv4 address are routed into this account's document root over plain HTTP port 80.

## Clarification: what a valid provider must expose

Apache's documented behavior is precise: for an address/port already hosting name-based virtual hosts, an unmatched Host header goes to the primary (first-configured) name-based virtual host. A wildcard _default_ vhost does not override an address/port already used by name-based vhosts. Therefore the provider must either:

1. make our account the primary/default name-based vhost for the relevant public IPv4:80 listener; or
2. give us a dedicated public IPv4 address where our site is the only/default vhost.

A provider's generic server welcome page, "default domain" redirect, parked domain feature, wildcard subdomain, or direct-IP preview is not sufficient unless the response body is our marker page for Host: cfh.wapp.wii.com.

- Apache documentation: https://httpd.apache.org/docs/current/en/vhosts/examples.html


## Additional VPS candidate: NeoHeberg — IPv4 requires payment

NeoHeberg advertises a free VPS with root access, 512 MB RAM, 5 GB storage, and a public IPv6 address. Its pricing page lists a dedicated IPv4 address as an optional add-on costing €1.50/month. The free tier therefore does not meet our public IPv4 port-80 requirement at $0.

- https://neoheberg.fr/en/prices

Decision: reject for this project. Do not add the paid IPv4 option; paid provisioning is not authorized.

## Current search result

Recent screening has not found a new provider that simultaneously offers:
- a free public IPv4 address (not merely IPv6 or NAT port mappings);
- inbound TCP port 80;
- plain HTTP without forced HTTPS;
- control of the default virtual host or raw TCP forwarding that preserves the original Host header.

Do not treat a public IPv6 address, a shared NAT port range, a custom-domain website front end, or a free web-hosting subdomain as equivalent to this requirement.


## New candidates screened (2026-12-21)

### FreeVPS.edu.pl — reject; serious fulfillment/reputation concerns

The site advertises a free VPS with a dedicated IPv4, but its published application guide requires student or developer eligibility verification. More importantly, independent user reports describe VPS orders remaining pending, ad-click activation loops, failed verification, and requests for payment-card verification despite the advertised no-card claim. Trustpilot currently shows 2.0/5 from 12 reviews, with 92% one-star ratings.

- Provider plan: https://freevps.edu.pl/vps-free.php
- Provider eligibility guide: https://freevps.edu.pl/documentation.php
- Trustpilot: https://www.trustpilot.com/review/freevps.edu.pl
- Independent discussion: https://lemmy.world/post/44610080

Decision: reject. Do not register, submit identity/student documents, click ad activation offers, or provide payment details. The dedicated IPv4 and port-80 claims are unverified.

### FOSSVPS — legitimate-looking community offer, but NAT/IPv6 rather than dedicated IPv4

The current community offer is limited to open-source developers, requires an application and reputation checks, and provides NAT plus IPv6 rather than a dedicated public IPv4. The posted locations and end dates show the US Los Angeles offer ending December 21, 2026, while the Moldova offer is listed through January 31, 2027. Even if accepted, NAT plus IPv6 does not establish an unshared public IPv4 listener on TCP/80.

- Offer details: https://lowendtalk.com/discussion/213887/alexhost-hosteroid-and-fossvps-collaboration
- Community mirror: https://www.lowendspirit.com/discussion/10470/alexhost-hosteroid-and-fossvps-collaboration

Decision: not suitable for the required IPv4 port-80 test. No application submitted.

## Updated screening rule

Do not treat a provider's advertised dedicated IPv4 as verified until the service is actually provisioned and a public external test confirms:
1. the assigned IPv4 is reachable on TCP/80;
2. plain HTTP is served without forced HTTPS;
3. a request to that IPv4 with Host: cfh.wapp.wii.com reaches our marker page.

No provider has passed all three checks in this research.


## Strongest new lead: HostPeppy 72-hour VPS trial (2026-12-21)

HostPeppy's official trial page advertises a temporary Linux VPS with a dedicated IPv4, full root SSH, and no payment method, lasting 72 hours plus a 48-hour read-only/retrieval grace period. Applications are manually reviewed, usually 4–24 hours, and require full name, email, WhatsApp number, and intended-use details.

- Official trial page: https://hostpeppy.com/vps-hosting-trial

Relevant published claims:
- Dedicated IPv4, explicitly not shared or NAT.
- Full root SSH access.
- No card, UPI, or other payment method required.
- Trial automatically expires; no auto-billing.
- 72 hours live access, then 48-hour grace period.
- Manual approval and project-use application required.
- Trial is hosted in an Indian datacenter.
- The FAQ says there are no port restrictions, but the provider has not specifically confirmed inbound TCP/80 for this project.

Decision: **promising but unverified**. This is the first new candidate in this round that explicitly advertises a dedicated IPv4 and root access for a short free trial. Do not submit the application or any personal/WhatsApp details without the user's explicit approval. Before applying, ask support to confirm:
1. inbound public IPv4 TCP port 80 is open and not filtered;
2. unencrypted HTTP is allowed and not redirected to HTTPS;
3. the user has full control of Apache/Nginx default virtual-host behavior, so Host: cfh.wapp.wii.com can serve the marker page;
4. the trial is available to a US applicant and no payment details or identity documents are required.

If approved, first test the server with a harmless marker page from an external network using the exact original Host header. Do not change Wii DNS unless that test passes and the user separately approves a Wii-side test.

## Other new leads rejected

### Vertex Nodes — free IPv6, paid/credit-based IPv4

The advertised free KVM VPS includes IPv6, while a dedicated public IPv4 is an optional 2,500-BOLTs upgrade. This is not a $0 public IPv4 endpoint. The site also describes a prepaid credit system for resource upgrades.

- https://vertexnodes.top/vps

Decision: reject for the no-cost IPv4 requirement.

### RackNerd / AdminBolt giveaway — time-limited giveaway, not a standing free plan

A third-party summary describes a 12-month VPS giveaway with dedicated IPv4, but it is a promotion/participation event rather than a continuously available provider free tier. The original promotion terms and current availability have not been verified from an official source.

- https://www.likacloud.com/deals/vps/racknerd-free-vps-adminbolt-giveaway-12-months/

Decision: do not treat as a current candidate until an official RackNerd/LowEndTalk announcement confirms that entries are still open and the exact terms.

### AlaVPS — new independent service listing reinforces rejection

A third-party service directory reports the free VPS offer as unfulfilled/dead, with multiple reports of accepted orders remaining pending or inaccessible. This is consistent with prior negative reports.

- https://fshy.ajam.dev/p/alavps/

Decision: remain rejected; do not create an account or submit information.


## HostPeppy deeper review (2026-12-21)

Official pages reviewed:
- Trial details: https://hostpeppy.com/vps-hosting-trial
- Terms: https://hostpeppy.com/terms-and-conditions
- Cancellation/refund and identity policy: https://hostpeppy.com/cancellations-and-refunds
- Contact: https://hostpeppy.com/contact-us
- About/company information: https://hostpeppy.com/about-us

### What the provider explicitly claims

The trial page currently says:
- dedicated IPv4, not shared or NAT;
- full root SSH access;
- "no port restrictions" and ability to configure the firewall;
- no card/payment method required;
- manual review, with trial activation generally within 4–24 hours on business days;
- 72-hour trial and 48-hour data-retrieval grace period;
- the provider's trial infrastructure is in India;
- trial application asks for project/use-case details and contact information.

This is stronger than the previous evidence: the provider explicitly claims no port restrictions. However, it does not explicitly state that inbound public IPv4 TCP/80 is open at the network edge, nor that an unknown Host header can be served by the customer's Apache default vhost. Root access makes configuring Apache likely, but cannot override an upstream provider firewall if one exists.

### Important account/privacy and policy caveats

- The cancellation/refund page says users of its services must provide accurate, verifiable account information and may be asked for KYC/identity documents. This appears broader than the trial page's "no complicated verification" language. Ask whether a US trial applicant must provide ID, address, or other documents before submitting any personal information.
- The trial page asks for a WhatsApp number. Do not provide one unless the user explicitly approves.
- The terms prohibit port scanning, brute-force attacks, network abuse, and illegal activity. Our intended test is a single harmless HTTP marker page and a few controlled HTTP requests to our own server, not port scanning. Describe the use case honestly and ask the provider to approve it.
- The trial is explicitly temporary and data is erased after the grace period. Do not place irreplaceable data there.
- The provider is India-based and the trial is in an Indian datacenter; latency from the US may be high. The user only needs a brief connectivity test, so latency is not automatically disqualifying.
- Company/about page says HostPeppy Private Limited was incorporated in August 2026 and identifies Net2Secure as its parent company. This is provider-published information, not independent verification of service quality.

### Current decision

HostPeppy remains the strongest lead found so far, but it is **not yet verified for the Wii use case**. Do not apply, provide WhatsApp/personal details, upload identity documents, or accept any paid upgrade without explicit user approval.

Before any application, obtain written answers from support:
1. Is a US applicant eligible for the free 72-hour trial?
2. Is any ID/KYC/address/WhatsApp verification required? If yes, exactly what?
3. Is inbound public IPv4 TCP port 80 open from arbitrary external networks, not merely locally allowed by the VPS firewall?
4. Can the trial user configure Apache's first/default vhost so a request with Host: cfh.wapp.wii.com serves the account's own marker page?
5. Is plain HTTP allowed without forced HTTPS or an edge proxy redirect?
6. Is a single harmless HTTP marker page and a small number of controlled requests for compatibility testing permitted under the trial's acceptable-use policy?

Support contact published by the provider: support@hostpeppy.com. No message has been sent.

## Conclusion

No verified free service currently meets all requirements:

1. public IPv4 TCP port 80;
2. plain HTTP without forced HTTPS;
3. arbitrary original Host header accepted at the public edge;
4. no ownership/verification requirement for wapp.wii.com;
5. temporary test availability.

Do not change Wii DNS based on the current evidence. Continue only if a provider explicitly confirms catch-all/default-vhost behavior for unknown Host headers on public port 80, or offers raw TCP port 80 forwarding.

## Safe next step

Ask a provider's support team this exact technical question before creating an account:

"On your free plan, if a request reaches your shared IPv4 address on TCP port 80 with an HTTP Host header for a domain that is not attached to any customer account, will your edge/web server route that request to my account's default site? Can you confirm this works over unencrypted HTTP and does not redirect to HTTPS?"

A response about custom domains, parked domains, wildcard subdomains, or SSL alone does not answer the question.
