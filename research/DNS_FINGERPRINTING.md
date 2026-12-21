# DNS fingerprinting

The `tools/dns_fingerprint.py` utility summarizes DNS query logs from a Wii test session. It does not scan the network, alter DNS answers, decrypt traffic, or identify a person.

## Supported input

- dnsmasq query lines, for example: `query[A] example.com from 192.168.1.20`
- JSON Lines records with a required `name` and optional `qtype` and `client` fields.

## Run

```bash
python tools/dns_fingerprint.py path/to/dns-query.log
python tools/dns_fingerprint.py path/to/dns-query.log --output report.json
```

The report counts queried names, DNS record types, and client labels. Treat logs as potentially sensitive: review and redact client addresses before sharing them publicly.

## Wii test procedure

1. Capture DNS query logs from a router or resolver you administer.
2. Start with the Wii idle at the System Menu and record a short baseline.
3. Launch one built-in service at a time and record another short sample.
4. Compare domains and record types between samples.
5. Repeat a test to distinguish stable service traffic from background noise.

Do not block domains during initial collection. A domain appearing in a log does not prove it is required, exploitable, or safe to redirect. DNS names alone cannot establish an HTTP exploit or code-execution path.
