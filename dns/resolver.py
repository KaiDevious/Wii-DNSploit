"""Small, allowlisted DNS test resolver for Wii DNSploit.

Safe defaults: loopback only, non-standard port, explicit client allowlist.
Do not deploy as an unrestricted public recursive resolver.
"""
from __future__ import annotations

import argparse
import ipaddress
import json
import logging
from pathlib import Path
from typing import Any

from dnslib import A, DNSRecord, QTYPE, RCODE, RR
from dnslib.server import DNSServer, BaseResolver

LOG = logging.getLogger("wii_dnsploit")


def load_config(path: str | Path) -> dict[str, Any]:
    data = json.loads(Path(path).read_text(encoding="utf-8"))
    required = {"listen", "port", "upstream", "upstream_port", "allowed_clients", "overrides"}
    missing = required - data.keys()
    if missing:
        raise ValueError(f"Missing config keys: {', '.join(sorted(missing))}")
    listen_ip = ipaddress.ip_address(data["listen"])
    ipaddress.ip_address(data["upstream"])
    if not listen_ip.is_loopback:
        raise ValueError("The prototype resolver may bind only to a loopback address")
    if not isinstance(data["allowed_clients"], list) or not data["allowed_clients"]:
        raise ValueError("allowed_clients must be a non-empty list")
    if not isinstance(data["overrides"], dict):
        raise ValueError("overrides must be a JSON object")
    if not 1 <= int(data["port"]) <= 65535 or not 1 <= int(data["upstream_port"]) <= 65535:
        raise ValueError("Ports must be between 1 and 65535")
    data["allowed_clients"] = [ipaddress.ip_network(x, strict=False) for x in data["allowed_clients"]]
    normalized = {}
    for name, address in data["overrides"].items():
        ipaddress.IPv4Address(address)
        normalized[name.rstrip(".").lower() + "."] = address
    data["overrides"] = normalized
    return data


class WiiDNSResolver(BaseResolver):
    def __init__(self, config: dict[str, Any]):
        self.config = config

    def resolve(self, request: DNSRecord, handler: Any) -> DNSRecord:
        client = ipaddress.ip_address(handler.client_address[0])
        reply = request.reply()
        if not any(client in network for network in self.config["allowed_clients"]):
            reply.header.rcode = RCODE.REFUSED
            return reply

        question = request.q
        name = str(question.qname).rstrip(".").lower() + "."
        qtype = QTYPE[question.qtype]
        override = self.config["overrides"].get(name)

        if override and qtype == "A":
            reply.add_answer(RR(name, QTYPE.A, rdata=A(override), ttl=60))
            LOG.info("override client=%s name=%s type=%s answer=%s",
                     client, name, qtype, override)
            return reply

        try:
            upstream = request.send(
                self.config["upstream"],
                port=int(self.config["upstream_port"]),
                timeout=3,
                tcp=(handler.protocol == "tcp"),
            )
            return DNSRecord.parse(upstream)
        except Exception as exc:
            LOG.warning("upstream failure name=%s type=%s error=%s", name, qtype, exc)
            reply.header.rcode = RCODE.SERVFAIL
            return reply


def main() -> None:
    parser = argparse.ArgumentParser(description="Wii DNSploit controlled DNS test resolver")
    parser.add_argument("--config", default="dns/rules.example.json")
    parser.add_argument("--tcp", action="store_true", help="serve TCP as well as UDP")
    args = parser.parse_args()

    config = load_config(args.config)
    resolver = WiiDNSResolver(config)
    address, port = config["listen"], int(config["port"])
    logging.basicConfig(level=logging.INFO, format="%(asctime)s %(levelname)s %(message)s")
    LOG.info("Starting restricted DNS test service on %s:%d", address, port)
    servers = [DNSServer(resolver, port=port, address=address, tcp=False)]
    if args.tcp:
        servers.append(DNSServer(resolver, port=port, address=address, tcp=True))
    for server in servers:
        server.start_thread()
    try:
        for server in servers:
            server.thread.join()
    except KeyboardInterrupt:
        for server in servers:
            server.stop()


if __name__ == "__main__":
    main()
