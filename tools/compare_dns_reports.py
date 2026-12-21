#!/usr/bin/env python3
"""Compare two JSON reports produced by dns_fingerprint.py."""
from __future__ import annotations

import argparse
import json
from pathlib import Path


def compare(before: dict, after: dict) -> dict:
    def counts(report: dict) -> dict[str, int]:
        result = {}
        for item in report.get("domains", []):
            name = str(item.get("name", "")).lower()
            count = item.get("count", 0)
            if name and isinstance(count, int) and count >= 0:
                result[name] = count
        return result

    old, new = counts(before), counts(after)
    added = sorted(set(new) - set(old))
    removed = sorted(set(old) - set(new))
    changed = [
        {"name": name, "before": old[name], "after": new[name], "delta": new[name] - old[name]}
        for name in sorted(set(old) & set(new)) if old[name] != new[name]
    ]
    return {
        "before_total": before.get("total_queries", 0),
        "after_total": after.get("total_queries", 0),
        "new_domains": [{"name": name, "count": new[name]} for name in added],
        "missing_domains": [{"name": name, "count": old[name]} for name in removed],
        "frequency_changes": changed,
        "note": "A DNS difference is an observation, not proof that a domain is required or exploitable.",
    }


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("before", type=Path)
    parser.add_argument("after", type=Path)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    result = json.dumps(compare(json.loads(args.before.read_text()), json.loads(args.after.read_text())), indent=2)
    if args.output:
        args.output.write_text(result + "\n", encoding="utf-8")
    print(result)


if __name__ == "__main__":
    main()
