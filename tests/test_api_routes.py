"""Check that the draft REST route declarations agree, without running firmware."""

import re
import unittest
from collections import Counter
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


class DraftRestRouteTests(unittest.TestCase):
    def test_documented_routes_match_firmware_table(self):
        docs = (ROOT / "docs/API.md").read_text(encoding="utf-8")
        firmware = (ROOT / "firmware/src/api.cpp").read_text(encoding="utf-8")

        # Route declarations occupy a whole Markdown line. Inline examples and
        # explicitly unsupported routes in prose are not declarations.
        documented = Counter(
            (method, target.partition("?")[0])
            for method, target in re.findall(
                r"^`([A-Z]+) (/api/v1/[^\s`]+)`[ \t]*$", docs, re.MULTILINE
            )
        )

        table = re.search(r"\bconst Route kRoutes\[\]\s*=\s*\{(.*?)^\};", firmware,
                          re.MULTILINE | re.DOTALL)
        self.assertIsNotNone(table, "Could not find kRoutes in firmware/src/api.cpp")
        listed = Counter(re.findall(
            r'^[ \t]*\{\s*"([A-Z]+)"\s*,\s*"([^"]+)"\s*,', table.group(1),
            re.MULTILINE,
        ))

        self.assertTrue(documented, "No route declarations found in docs/API.md")
        self.assertTrue(listed, "No route entries found in kRoutes")
        self.assertEqual(
            {route: count for route, count in documented.items() if count > 1},
            {}, "Duplicate route declarations in docs/API.md",
        )
        self.assertEqual(
            {route: count for route, count in listed.items() if count > 1},
            {}, "Duplicate route entries in kRoutes",
        )
        self.assertEqual(
            set(documented), set(listed),
            "Draft routes differ between docs/API.md and firmware/src/api.cpp",
        )


if __name__ == "__main__":
    unittest.main()
