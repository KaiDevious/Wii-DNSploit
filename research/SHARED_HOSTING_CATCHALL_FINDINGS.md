# Shared Hosting Catch-All / Original Host Findings

Date: 2026-12-21

## Objective

Find a no-cost HTTP host that can receive the Wii User Agreements request on plain TCP port 80 while the HTTP request retains:

- Host: cfh.wapp.wii.com
- Path: /eula/049/en.html

The host must route an unowned Nintendo hostname to our harmless marker page. A normal free subdomain or a custom-domain alias is not enough.

## Technical distinction

DNS determines the destination address. The HTTP Host header remains the requested hostname. The web server or edge proxy must therefore accept an unknown Host header and route it to the intended site.

Apache supports a default name-based virtual host: when no configured ServerName or ServerAlias matches an address/port pair, the first vhost for that pair receives the request. This behavior depends on server configuration and is not something a shared-hosting customer can assume or configure. See Apache documentation:

- https://httpd.apache.org/docs/current/en/vhosts/examples.html
- https://httpd.apache.org/docs/2.4/vhosts/name-based.html

LiteSpeed's documentation describes listener-to-vhost mappings and configured virtual hosts; shared-hosting customers generally cannot change the server-wide listener/default-vhost mapping:

- https://docs.openlitespeed.org/config/
- https://docs.litespeedtech.com/lsws/native/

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
