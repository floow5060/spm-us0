"""Offline tests for the documentation renderer. No game inputs required."""

from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch
from xml.etree import ElementTree

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import update_progress as progress


class ProgressTests(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name)
        (self.root / "docs").mkdir()
        for name in ("README.md", "docs/COVERAGE.md"):
            (self.root / name).write_text(
                f"Before\n{progress.START}\n{progress.END}\nAfter\n", encoding="utf-8"
            )
        root = patch.object(progress, "ROOT", self.root)
        root.start()
        self.addCleanup(root.stop)

    def test_map_partitions_game_bytes(self):
        game = dict(total_bytes=100, source_span_bytes=70, strict_bytes=50, linked_bytes=10)
        svg = ElementTree.fromstring(progress.coverage_map(game))
        labels = [node.text for node in svg.iter() if node.text and node.text.endswith(" bytes")]
        self.assertEqual(labels, ["10 bytes", "40 bytes", "20 bytes", "30 bytes"])

    def test_bad_markers_are_rejected(self):
        path = self.root / "README.md"
        path.write_text(progress.START * 2 + progress.END, encoding="utf-8")
        with self.assertRaises(ValueError):
            progress.replace_block(path, "replacement")

    def test_verification_failure_stops_writes(self):
        results = [subprocess.CompletedProcess([], 0), subprocess.CalledProcessError(1, "verify.py")]
        with patch.object(sys, "argv", ["update_progress.py", "--write"]), patch.object(
            subprocess, "run", side_effect=results
        ):
            with self.assertRaises(subprocess.CalledProcessError):
                progress.main()
        self.assertFalse((self.root / "docs/progress").exists())

    def test_check_does_not_write(self):
        with patch.object(progress, "verified_data", return_value=({}, "")), patch.object(
            progress, "render", return_value={"README.md": "updated"}
        ), patch.object(sys, "argv", ["update_progress.py", "--check"]):
            with self.assertRaisesRegex(SystemExit, "README.md"):
                progress.main()
        self.assertIn("Before", (self.root / "README.md").read_text(encoding="utf-8"))


if __name__ == "__main__":
    unittest.main()
