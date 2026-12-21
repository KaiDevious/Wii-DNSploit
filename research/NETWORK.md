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
