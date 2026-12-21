#!/usr/bin/env python3
"""Summarize DNS query logs for authorized Wii network research.

Accepts dnsmasq-style lines containing "query[TYPE] NAME from CLIENT" and
JSON Lines records with "name", optional "qtype", and optional "client".
Only aggregate metadata is emitted; packet payloads are not inspected.
"""
from __future__ import annotations

import argparse
import json
import re
from collections import Counter
from pathlib import Path

DNSMASQ_QUERY = re.compile(
    r"query\[(?P<qtype>[A-Za-z0-9]+)\]\s+(?P<name>\S+)\s+from\s+(?P<client>\S+)"
)


def normalize_name(name: str) -> str:
    name = name.strip().rstrip(".").lower()
    if not name or len(name) > 253:
        raise ValueError("invalid DNS name")
    labels = name.split(".")
    if any(not label or len(label) > 63 for label in labels):
        raise ValueError("invalid DNS name")
    return name + "."


def parse_line(line: str) -> tuple[str, str, str] | None:
    match = DNSMASQ_QUERY.search(line)
    if match:
        try:
            return (
                normalize_name(match.group("name")),
                match.group("qtype").upper(),
                match.group("client"),
            )
        except ValueError:
            return None

    try:
        item = json.loads(line)
    except json.JSONDecodeError:
        return None
    if not isinstance(item, dict) or "name" not in item:
        return None
    try:
        return (
            normalize_name(str(item["name"])),
            str(item.get("qtype", "UNKNOWN")).upper(),
            str(item.get("client", "unknown")),
        )
    except ValueError:
        return None


def summarize(lines: list[str]) -> dict:
    names: Counter[str] = Counter()
    qtypes: Counter[str] = Counter()
    clients: Counter[str] = Counter()
    total = 0
    for line in lines:
        parsed = parse_line(line)
        if parsed is None:
            continue
        name, qtype, client = parsed
        names[name] += 1
        qtypes[qtype] += 1
        clients[client] += 1
        total += 1
    return {
        "total_queries": total,
        "domains": [{"name": k, "count": v} for k, v in names.most_common()],
        "query_types": dict(qtypes.most_common()),
        "clients": dict(clients.most_common()),
    }


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("logfile", type=Path, help="DNS query log (text or JSONL)")
    parser.add_argument("--output", type=Path, help="optional JSON report path")
    args = parser.parse_args()
    report = summarize(args.logfile.read_text(encoding="utf-8", errors="replace").splitlines())
    rendered = json.dumps(report, indent=2)
    if args.output:
        args.output.write_text(rendered + "\n", encoding="utf-8")
    print(rendered)


if __name__ == "__main__":
    main()
