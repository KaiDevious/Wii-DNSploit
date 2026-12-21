import unittest

from tools.compare_dns_reports import compare


class DNSReportComparisonTests(unittest.TestCase):
    def test_domains_query_types_and_clients(self):
        result = compare(
            {
                "total_queries": 4,
                "domains": [{"name": "menu.example.", "count": 3}, {"name": "old.example.", "count": 1}],
                "query_types": {"A": 3, "AAAA": 1},
                "clients": {"192.0.2.2": 4},
            },
            {
                "total_queries": 6,
                "domains": [{"name": "menu.example.", "count": 5}, {"name": "new.example.", "count": 1}],
                "query_types": {"A": 5, "HTTPS": 1},
                "clients": {"192.0.2.2": 6},
            },
        )
        self.assertEqual(result["domains"]["added"], {"new.example.": 1})
        self.assertEqual(result["domains"]["removed"], {"old.example.": 1})
        self.assertEqual(result["domains"]["changed"]["menu.example."],
                         {"before": 3, "after": 5, "delta": 2})
        self.assertEqual(result["query_types"]["added"], {"HTTPS": 1})
        self.assertEqual(result["query_types"]["removed"], {"AAAA": 1})
        self.assertEqual(result["clients"]["changed"]["192.0.2.2"],
                         {"before": 4, "after": 6, "delta": 2})

    def test_ignores_malformed_entries_and_boolean_counts(self):
        result = compare(
            {"domains": [{"name": "bad.example", "count": True}, None]},
            {"domains": [{"name": "good.example", "count": 2}]},
        )
        self.assertEqual(result["domains"]["added"], {"good.example": 2})
        self.assertEqual(result["domains"]["removed"], {})


if __name__ == "__main__":
    unittest.main()
