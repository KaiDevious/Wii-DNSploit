import ipaddress
import json

import pytest
from dnslib import DNSRecord, QTYPE, RCODE
from dnslib.server import BaseResolver

from dns.resolver import WiiDNSResolver, load_config


def config(tmp_path):
    path = tmp_path / "rules.json"
    path.write_text(json.dumps({
        "listen": "127.0.0.1",
        "port": 5353,
        "upstream": "1.1.1.1",
        "upstream_port": 53,
        "allowed_clients": ["127.0.0.1/32"],
        "overrides": {"test.wii-dnsploit.invalid": "192.0.2.10"}
    }))
    return load_config(path)


class Handler:
    client_address = ("127.0.0.1", 12345)
    protocol = "udp"


def test_config_normalizes_override_names(tmp_path):
    cfg = config(tmp_path)
    assert cfg["overrides"]["test.wii-dnsploit.invalid."] == "192.0.2.10"
    assert cfg["allowed_clients"] == [ipaddress.ip_network("127.0.0.1/32")]


def test_override_returns_configured_test_ip(tmp_path):
    resolver = WiiDNSResolver(config(tmp_path))
    request = DNSRecord.question("test.wii-dnsploit.invalid", "A")
    response = resolver.resolve(request, Handler())
    assert response.header.rcode == RCODE.NOERROR
    assert str(response.rr[0].rdata) == "192.0.2.10"


def test_disallowed_client_is_refused(tmp_path):
    resolver = WiiDNSResolver(config(tmp_path))

    class OutsideHandler:
        client_address = ("192.0.2.55", 12345)
        protocol = "udp"

    response = resolver.resolve(DNSRecord.question("example.com"), OutsideHandler())
    assert response.header.rcode == RCODE.REFUSED


def test_invalid_override_ip_fails_closed(tmp_path):
    path = tmp_path / "bad.json"
    path.write_text(json.dumps({
        "listen": "127.0.0.1", "port": 5353,
        "upstream": "1.1.1.1", "upstream_port": 53,
        "allowed_clients": ["127.0.0.1/32"],
        "overrides": {"bad.invalid": "not-an-ip"}
    }))
    with pytest.raises(ValueError):
        load_config(path)
