import unittest
from toolkit import diagnose, FAULTS
class Regression(unittest.TestCase):
    def test_nominal(self):
        r=diagnose();self.assertTrue(r["passed"]);self.assertEqual(len(r["checks"]),7);self.assertTrue(all(r["checks"].values()))
    def test_faults(self):
        for fault in FAULTS[1:]:
            with self.subTest(fault=fault):
                r=diagnose(fault);self.assertFalse(r["passed"]);self.assertEqual([k for k,v in r["checks"].items() if not v],[fault])
    def test_invalid(self):
        with self.assertRaises(ValueError):diagnose("bad")
