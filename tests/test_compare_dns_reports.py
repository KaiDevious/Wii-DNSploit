import unittest

from tools.compare_dns_reports import compare


class DNSReportComparisonTests(unittest.TestCase):
    def test_added_removed_and_frequency_changes(self):
        result = compare(
            {"total_queries": 4, "domains": [
                {"name": "menu.example.", "count": 3},
                {"name": "old.example.", "count": 1},
            ]},
            {"total_queries": 6, "domains": [
                {"name": "menu.example.", "count": 5},
                {"name": "new.example.", "count": 1},
            ]},
        )
        self.assertEqual(result["new_domains"], [{"name": "new.example.", "count": 1}])
        self.assertEqual(result["missing_domains"], [{"name": "old.example.", "count": 1}])
        self.assertEqual(result["frequency_changes"], [
            {"name": "menu.example.", "before": 3, "after": 5, "delta": 2}
        ])


if __name__ == "__main__":
    unittest.main()
