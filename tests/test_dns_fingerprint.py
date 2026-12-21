import unittest

from tools.dns_fingerprint import normalize_name, parse_line, summarize


class DNSFingerprintTests(unittest.TestCase):
    def test_normalize_name(self):
        self.assertEqual(normalize_name("NINTENDO.COM."), "nintendo.com.")

    def test_dnsmasq_line(self):
        parsed = parse_line("Dec 20 12:00:00 dnsmasq[1]: query[A] example.com from 192.168.1.20")
        self.assertEqual(parsed, ("example.com.", "A", "192.168.1.20"))

    def test_json_line(self):
        parsed = parse_line('{"name":"api.example.net","qtype":"AAAA","client":"wii"}')
        self.assertEqual(parsed, ("api.example.net.", "AAAA", "wii"))

    def test_summary_aggregates(self):
        report = summarize([
            "query[A] example.com from wii",
            "query[AAAA] example.com from wii",
            "not a DNS query",
        ])
        self.assertEqual(report["total_queries"], 2)
        self.assertEqual(report["domains"], [{"name": "example.com.", "count": 2}])
        self.assertEqual(report["query_types"], {"A": 1, "AAAA": 1})


if __name__ == "__main__":
    unittest.main()
