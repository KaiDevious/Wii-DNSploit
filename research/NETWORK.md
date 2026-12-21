# Wii network research

## DNS basics

- DNS normally uses UDP port 53; TCP port 53 is also part of standard DNS behavior.
- A DNS server returns address records; it does not serve the resulting web page.
- The Wii must be able to reach the address returned by DNS using the protocol and port expected by the application.
- Redirecting an HTTPS hostname can fail because the destination may not have a certificate trusted by the Wii.

## Controlled test approach

1. Use a hostname under a reserved testing domain such as `.invalid`.
2. Query the resolver from a development machine first.
3. Confirm the resolver only accepts queries from explicitly allowed client networks.
4. Confirm unrelated names are forwarded to the configured upstream.
5. Only then test a hostname and service that the Wii is documented to request.

## Logging policy

Log timestamp, client IP (or a privacy-preserving masked form), queried name, record type, and response code. Do not log payloads, credentials, or unrelated browsing content. Provide a way to disable query logging.


## Managed rewrite testing with NextDNS

For an initial hardware test, an existing NextDNS profile can answer a dedicated test hostname with a custom A/AAAA/CNAME rewrite while continuing to resolve ordinary names recursively. This avoids exposing a self-hosted open resolver.

Important limitations:
- This is profile-based managed DNS, not the Wii-DNSploit Python resolver.
- Plain IPv4 DNS needs the network public IP linked to the intended NextDNS profile.
- Use the profile-specific DNS addresses shown in NextDNS Setup; do not guess or substitute generic anycast addresses.
- Never redirect Nintendo production endpoints for this test.
- DNS rewrites only change name resolution. They do not bypass HTTPS certificate checks or make an unavailable web service appear.


## NextDNS linked-IP endpoint verification (important)

NextDNS distinguishes generic anycast DNS addresses from profile-linked plain-IPv4 DNS addresses:
- For plain UDP/IPv4, the public network IP must be linked to the intended profile.
- The profile's assigned Linked IP DNS servers are the appropriate plain-DNS endpoints; generic `45.90.28.0` / `45.90.30.0` addresses are not interchangeable with profile-assigned linked addresses in every setup.
- The linked public IP can change. Verify the profile's Setup page shows the current network as linked before testing.
- NextDNS documents the linked-IP mechanism here: https://help.nextdns.io/t/g9hmvan/what-is-linked-ip

The user's previously recorded router DNS values were `45.90.28.156` and `45.90.30.156`, but these are historical notes, not proof that the values are still current or that the profile is presently linked. Verify them against the current Setup page before configuring the Wii.

NextDNS DNS rewrites are profile-scoped custom A, AAAA, or CNAME records (up to 500 per profile): https://docs.nextdns.io/api-reference/profiles/rewrites
Creating/deleting rewrites through the API requires an API key. Do not request or store that key in chat or commit it to GitHub. A manual dashboard action is preferable for a one-off test.
