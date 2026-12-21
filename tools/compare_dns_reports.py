#!/usr/bin/env python3
"""Compare two JSON reports produced by dns_fingerprint.py."""
from __future__ import annotations

import argparse
import json
from pathlib import Path


def _counter(report: dict, key: str) -> dict[str, int]:
    value = report.get(key, {})
    if not isinstance(value, dict):
        return {}
    return {
        str(name): count for name, count in value.items()
        if isinstance(count, int) and not isinstance(count, bool) and count >= 0
    }


def _changes(before: dict[str, int], after: dict[str, int]) -> dict:
    return {
        "added": {key: after[key] for key in sorted(after.keys() - before.keys())},
        "removed": {key: before[key] for key in sorted(before.keys() - after.keys())},
        "changed": {
            key: {"before": before[key], "after": after[key], "delta": after[key] - before[key]}
            for key in sorted(before.keys() & after.keys()) if before[key] != after[key]
        },
    }


def compare(before: dict, after: dict) -> dict:
    def domain_counts(report: dict) -> dict[str, int]:
        result = {}
        items = report.get("domains", [])
        if not isinstance(items, list):
            return result
        for item in items:
            if not isinstance(item, dict):
                continue
            name = str(item.get("name", "")).strip().lower()
            count = item.get("count", 0)
            if name and isinstance(count, int) and not isinstance(count, bool) and count >= 0:
                result[name] = result.get(name, 0) + count
        return result

    old_domains, new_domains = domain_counts(before), domain_counts(after)
    return {
        "before_total": before.get("total_queries", 0),
        "after_total": after.get("total_queries", 0),
        "domains": _changes(old_domains, new_domains),
        "query_types": _changes(_counter(before, "query_types"), _counter(after, "query_types")),
        "clients": _changes(_counter(before, "clients"), _counter(after, "clients")),
        "note": "Differences are observations only; they do not prove a domain is required or exploitable.",
    }


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("before", type=Path)
    parser.add_argument("after", type=Path)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    result = json.dumps(compare(json.loads(args.before.read_text()), json.loads(args.after.read_text())), indent=2)
    if args.output:
        args.output.write_text(result + "\\n", encoding="utf-8")
    print(result)


if __name__ == "__main__":
    main()
