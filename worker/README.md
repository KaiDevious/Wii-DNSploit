# Cloudflare Worker hosting

This Worker provides the initial HTTP hosting layer for Wii DNSploit. It is deployed independently of the home-network IP and does not require router access, port forwarding, or a machine running Cloudflare Tunnel.

## Endpoints

- `/` — plain-text service status.
- `/health` — JSON health response.
- `/http-test/` — HTML response containing the exact marker used by the existing ingress test.

Unknown paths return JSON 404 responses. Only GET and HEAD are accepted.

## GitHub Actions setup

In the repository's **Settings → Secrets and variables → Actions → Repository secrets**, add:

- `CLOUDFLARE_API_TOKEN` — an API token with permission to edit Workers Scripts for the intended Cloudflare account.
- `CLOUDFLARE_ACCOUNT_ID` — the Cloudflare account ID that owns the Worker.

Do not put either value in source files, workflow YAML, issues, or chat messages. The token should be limited to the required account and Workers permissions.

The workflow `.github/workflows/deploy-cloudflare-worker.yml` deploys the Worker named `wii-dnsploit` to its `workers.dev` subdomain when changes to `worker/**` reach `main`, or when manually dispatched.

## Current scope and limitations

This is an HTTP hosting prototype, not a DNS server and not an exploit. It does not configure `wiidnsploit.linkpc.net`, proxy arbitrary DNS, or establish that the Wii can use the endpoints. Keep the existing DNS records unchanged until the HTTP service and the Wii's protocol/TLS compatibility have been tested separately.

GitHub Actions runners are temporary. They are suitable for deploying and testing the Worker, but not for operating a persistent Cloudflare Tunnel.
