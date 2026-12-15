import subprocess
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def run(program, value):
    return subprocess.run(
        [str(ROOT / program)], input=value + "\n",
        text=True, capture_output=True, check=False
    )


class MorseTests(unittest.TestCase):
    def assert_output(self, program, value, expected):
        result = run(program, value)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout.strip("\n"), expected)

    def test_encode(self):
        self.assert_output("encoder", "Hello World", ".... . .-.. .-.. --- / .-- --- .-. .-.. -..")

    def test_decode(self):
        self.assert_output("decoder", "... --- ...", "SOS")

    def test_round_trip(self):
        value = "ABCDEFGHIJKLMNOPQRSTUVWXYZ 0123456789 .,?!-/:;()'\"@"
        encoded = run("encoder", value)
        self.assertEqual(encoded.returncode, 0, encoded.stderr)
        self.assert_output("decoder", encoded.stdout.rstrip("\n"), value)

    def test_empty_and_spaces(self):
        self.assert_output("encoder", "", "")
        self.assert_output("decoder", "", "")
        self.assert_output("encoder", " A  B ", "/ .- / / -... /")
        self.assert_output("decoder", "/ .- / / -... /", " A  B ")

    def test_legacy_separator(self):
        self.assert_output("decoder", "... --- ... // .", "SOS. E")

    def test_invalid(self):
        for program, value in [("encoder", "#"), ("decoder", "......"), ("encoder", "A"*513), ("decoder", "."*4097)]:
            result = run(program, value)
            self.assertNotEqual(result.returncode, 0)
            self.assertTrue(result.stderr)


if __name__ == "__main__":
    unittest.main()
