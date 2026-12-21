# DNS fingerprinting and session comparison

The `tools/dns_fingerprint.py` utility summarizes DNS query logs from an authorized Wii test session. The companion `tools/compare_dns_reports.py` compares two summaries. These tools process DNS metadata only: they do not scan the network, alter answers, decrypt traffic, or identify a person.

## Supported input

- dnsmasq query lines, for example: `query[A] example.com from 192.168.1.20`
- JSON Lines records with a required `name` and optional `qtype` and `client` fields.

## Capture and summarize

```bash
python tools/dns_fingerprint.py path/to/dns-query.log --output menu-idle.json
python tools/dns_fingerprint.py path/to/launch-service.log --output service-launch.json
python tools/compare_dns_reports.py menu-idle.json service-launch.json --output comparison.json
```

The comparison reports added, removed, and changed domain counts, query-type counts, and client counts. It compares aggregate reports, not packet timing or payloads.

## Wii test procedure

1. Capture DNS query logs from a router or resolver you administer.
2. Record a short baseline with the Wii idle at the System Menu.
3. Launch exactly one built-in service and record a separate sample.
4. Repeat the same service test to check whether the observed changes recur.
5. Compare the reports. Record the console state, action, approximate capture duration, and whether the test was repeated.
6. Test another service only after saving the prior sample.

Do not block or redirect domains during initial collection. A domain appearing in a log does not prove it is required, exploitable, or safe to redirect. DNS names alone cannot establish an HTTP exploit or code-execution path.

## Suggested observation record

| Field | Record |
|---|---|
| Test ID | Unique label, e.g. `menu-idle-01` |
| Console state | System Menu / Internet Channel / named service |
| Action | What was launched or selected |
| Capture duration | Approximate minutes |
| Repetition | First run / repeat number |
| Result | Loaded / failed / timed out / other |
| Notes | Visible behavior and any network changes |

Treat logs as potentially sensitive. Redact public IP addresses, device identifiers, and unrelated household hostnames before sharing reports. Prefer anonymized client labels when possible.
