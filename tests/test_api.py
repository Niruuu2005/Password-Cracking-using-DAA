import unittest

from backend.app import app


class ApiTests(unittest.TestCase):
    def setUp(self):
        self.client = app.test_client()

    def test_health_endpoint(self):
        response = self.client.get("/api/health")
        self.assertEqual(response.status_code, 200)
        payload = response.get_json()
        self.assertTrue(payload["ok"])

    def test_simulate_endpoint(self):
        response = self.client.post(
            "/api/simulate",
            json={
                "targetPassword": "b1a2",
                "length": 4,
                "topK": 10,
                "charset": "abc12",
                "weights": "a:9,1:8,b:7,2:6,c:4",
                "mustHaveLetter": True,
                "mustHaveDigit": True,
                "firstMustBeLetter": True,
                "noAdjacentEqual": True,
            },
        )
        self.assertEqual(response.status_code, 200)
        payload = response.get_json()
        self.assertTrue(payload["ok"])
        self.assertIn("topCandidates", payload)
        self.assertIn("alphabeticalSequence", payload)
        self.assertIn("heuristicSequence", payload)


if __name__ == "__main__":
    unittest.main()
