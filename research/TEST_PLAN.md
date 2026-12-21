# Test plan

## Phase A — resolver unit tests

- Valid configured A override returns the configured test address.
- Unmatched names are forwarded to the configured upstream.
- Disallowed clients are rejected.
- Malformed configuration fails closed.
- Resolver binds to loopback by default.

## Phase B — network service

- Verify UDP port 53 and TCP port 53 availability with the selected provider.
- Confirm firewall rules restrict access to intended test clients.
- Confirm service survives restart and does not become an open resolver.
- Confirm logs can be disabled and are not retained longer than needed.

## Phase C — Wii compatibility

- Record console region and System Menu version.
- Back up current network settings (record them securely offline).
- Change DNS only for a controlled test.
- Test normal connectivity and one explicitly documented test hostname.
- Restore original DNS settings immediately if connectivity breaks.

## Pass criteria

A test passes only when the expected DNS answer and subsequent network behavior are observed and recorded. A DNS response alone does not demonstrate code execution or a working exploit.
