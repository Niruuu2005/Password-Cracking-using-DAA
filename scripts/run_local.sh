#!/usr/bin/env bash
set -e

REPO_ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$REPO_ROOT"

mkdir -p build

g++ -std=c++17 -O2 cpp/password_simulator.cpp -o build/password_simulator

echo "[OK] C++ engine built at build/password_simulator"

python3 backend/app.py
