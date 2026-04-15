from __future__ import annotations

import json
import os
import subprocess
from pathlib import Path
from typing import Dict, List

from flask import Flask, jsonify, request, send_from_directory

BASE_DIR = Path(__file__).resolve().parents[1]
FRONTEND_DIR = BASE_DIR / "frontend"
CPP_DIR = BASE_DIR / "cpp"
BUILD_DIR = BASE_DIR / "build"
# Windows requires a real PE executable, so keep the build artifact name
# platform-specific instead of reusing a checked-in Unix binary path.
EXECUTABLE_PATH = BUILD_DIR / ("password_simulator.exe" if os.name == "nt" else "password_simulator")

app = Flask(__name__, static_folder=str(FRONTEND_DIR), static_url_path="")


def ensure_engine_built() -> None:
    """Build the C++ executable if it does not exist yet."""
    BUILD_DIR.mkdir(parents=True, exist_ok=True)
    source_path = CPP_DIR / "password_simulator.cpp"

    if EXECUTABLE_PATH.exists() and EXECUTABLE_PATH.stat().st_mtime >= source_path.stat().st_mtime:
        return

    compile_command = [
        "g++",
        "-std=c++17",
        "-O2",
        str(source_path),
        "-o",
        str(EXECUTABLE_PATH),
    ]

    completed = subprocess.run(
        compile_command,
        capture_output=True,
        text=True,
        cwd=str(BASE_DIR),
    )

    if completed.returncode != 0:
        raise RuntimeError(
            "Failed to build C++ engine.\n"
            f"STDOUT:\n{completed.stdout}\n\nSTDERR:\n{completed.stderr}"
        )


def validate_payload(payload: Dict) -> Dict:
    """Validate and normalize incoming simulation input."""
    rules = {
        "targetPassword": str(payload.get("targetPassword", "b1a2")),
        "length": int(payload.get("length", 4)),
        "charset": str(payload.get("charset", "abc12")),
        "topK": int(payload.get("topK", 10)),
        "mustHaveLetter": bool(payload.get("mustHaveLetter", True)),
        "mustHaveDigit": bool(payload.get("mustHaveDigit", True)),
        "firstMustBeLetter": bool(payload.get("firstMustBeLetter", True)),
        "noAdjacentEqual": bool(payload.get("noAdjacentEqual", True)),
        "weights": str(payload.get("weights", "a:9,1:8,b:7,2:6,c:4")),
    }

    if rules["length"] <= 0:
        raise ValueError("length must be positive")
    if not rules["charset"]:
        raise ValueError("charset must not be empty")
    if rules["topK"] <= 0:
        raise ValueError("topK must be positive")

    return rules


def build_command(rules: Dict) -> List[str]:
    """Translate validated web input into CLI arguments for the C++ engine."""
    return [
        str(EXECUTABLE_PATH),
        "--json",
        "--target",
        rules["targetPassword"],
        "--length",
        str(rules["length"]),
        "--charset",
        rules["charset"],
        "--top-k",
        str(rules["topK"]),
        "--must-have-letter",
        "1" if rules["mustHaveLetter"] else "0",
        "--must-have-digit",
        "1" if rules["mustHaveDigit"] else "0",
        "--first-must-be-letter",
        "1" if rules["firstMustBeLetter"] else "0",
        "--no-adjacent-equal",
        "1" if rules["noAdjacentEqual"] else "0",
        "--weights",
        rules["weights"],
    ]


@app.get("/")
def serve_index():
    return send_from_directory(FRONTEND_DIR, "index.html")


@app.get("/api/health")
def health_check():
    try:
        ensure_engine_built()
        return jsonify({"ok": True, "engineBuilt": True})
    except Exception as error:  # pragma: no cover - defensive path
        return jsonify({"ok": False, "error": str(error)}), 500


@app.post("/api/simulate")
def simulate():
    try:
        payload = request.get_json(force=True, silent=False) or {}
        rules = validate_payload(payload)
        ensure_engine_built()

        completed = subprocess.run(
            build_command(rules),
            capture_output=True,
            text=True,
            cwd=str(BASE_DIR),
        )

        if completed.returncode != 0:
            return jsonify({"ok": False, "error": completed.stderr.strip() or "Simulation failed"}), 400

        result = json.loads(completed.stdout)
        result["ok"] = True
        result["feasibleWithinTopK"] = bool(result.get("targetInTopK", False))
        return jsonify(result)

    except ValueError as error:
        return jsonify({"ok": False, "error": str(error)}), 400
    except Exception as error:  # pragma: no cover - defensive path
        return jsonify({"ok": False, "error": str(error)}), 500


@app.get("/<path:path>")
def serve_static(path: str):
    return send_from_directory(FRONTEND_DIR, path)


if __name__ == "__main__":
    app.run(debug=True)
