import json
import os
import subprocess
from pathlib import Path
import unittest

BASE_DIR = Path(__file__).resolve().parents[1]
EXECUTABLE = BASE_DIR / "build" / ("password_simulator.exe" if os.name == "nt" else "password_simulator")


class EngineTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        BASE_DIR.joinpath("build").mkdir(exist_ok=True)
        subprocess.run(
            [
                "g++",
                "-std=c++17",
                "-O2",
                str(BASE_DIR / "cpp" / "password_simulator.cpp"),
                "-o",
                str(EXECUTABLE),
            ],
            check=True,
            cwd=BASE_DIR,
        )

    def test_default_case_returns_json(self):
        completed = subprocess.run(
            [str(EXECUTABLE), "--json"],
            check=True,
            capture_output=True,
            text=True,
            cwd=BASE_DIR,
        )
        data = json.loads(completed.stdout)
        self.assertEqual(data["targetPassword"], "b1a2")
        self.assertIn("attemptsAlphabetical", data)
        self.assertIn("attemptsHeuristic", data)
        self.assertIn("topCandidates", data)
        self.assertIn("alphabeticalSequence", data)
        self.assertIn("heuristicSequence", data)

    def test_heuristic_attempts_are_not_worse_for_demo_case(self):
        completed = subprocess.run(
            [str(EXECUTABLE), "--json", "--target", "b1a2"],
            check=True,
            capture_output=True,
            text=True,
            cwd=BASE_DIR,
        )
        data = json.loads(completed.stdout)
        self.assertLessEqual(data["attemptsHeuristic"], data["attemptsAlphabetical"])

    def test_attempt_counts_match_replay_sequences(self):
        completed = subprocess.run(
            [str(EXECUTABLE), "--json", "--target", "b1a2"],
            check=True,
            capture_output=True,
            text=True,
            cwd=BASE_DIR,
        )
        data = json.loads(completed.stdout)
        self.assertEqual(
            data["attemptsAlphabetical"],
            data["alphabeticalSequence"].index("b1a2") + 1,
        )
        self.assertEqual(
            data["attemptsHeuristic"],
            data["heuristicSequence"].index("b1a2") + 1,
        )


if __name__ == "__main__":
    unittest.main()
