# PassBound Lab

**PassBound Lab** is an educational web application for simulating constrained password cracking using **Backtracking**, **Branch and Bound**, and **heuristic-guided search**.

It is designed for academic demonstration, algorithm analysis, and presentation-ready explanation, not real-world offensive use. The project keeps the **core search engine in C++** and uses a **simple Flask backend + vanilla frontend** so the whole system is easy to understand, run, and present.

## Catchy one-line description
An educational password-search simulator that shows how smarter search beats brute force using Backtracking, Branch and Bound, and heuristics.

## Why this project exists
The original problem statement asks for more than just code that generates passwords. It asks for:

- constrained password generation
- minimized attempts
- feasibility detection
- backtracking
- branch and bound
- heuristic comparison
- complexity analysis
- NP / NP-complete discussion

This repository frames the project properly so the **implementation**, **web application**, and **documentation** all match the assignment.

## Repository structure

```text
passbound-lab/
├── backend/
│   ├── app.py
│   └── requirements.txt
├── cpp/
│   └── password_simulator.cpp
├── docs/
│   ├── API_CONTRACT.md
│   ├── ARCHITECTURE.md
│   ├── COMPLEXITY_AND_NP.md
│   ├── MASTER_BUILD_PROMPT.md
│   ├── PRESENTATION_GUIDE.md
│   ├── PROBLEM_ALIGNMENT.md
│   ├── PROJECT_OVERVIEW.md
│   ├── TESTING_CHECKLIST.md
│   └── USER_FLOW.md
├── frontend/
│   ├── app.js
│   ├── index.html
│   └── styles.css
├── scripts/
│   └── run_local.sh
├── tests/
│   ├── test_api.py
│   └── test_engine.py
└── README.md
```

## Main features

- Generate valid passwords under configurable rules
- Compare **alphabetical backtracking** vs **heuristic backtracking**
- Use **Branch and Bound** to find top-K likely passwords
- Detect whether the target appears within top-K guesses
- Show search-space size and practical efficiency differences
- Present theory notes on **exponential complexity** and **NP-style discussion**
- Use a clean web interface that is easy to demonstrate in a presentation

## Tech stack

- **C++**: core algorithm engine
- **Python Flask**: backend API wrapper around the C++ executable
- **HTML + CSS + Vanilla JavaScript**: simple frontend

## Quick start

### 1. Create a virtual environment
```bash
python3 -m venv .venv
source .venv/bin/activate
```

### 2. Install backend dependencies
```bash
pip install -r backend/requirements.txt
```

### 3. Run the app
```bash
bash scripts/run_local.sh
```

This script will:
- build the C++ simulator
- start the Flask backend
- serve the frontend through the backend

Then open:

```
http://127.0.0.1:5000
```

## Default demo input

- Target password: `b1a2`
- Length: `4`
- Charset: `abc12`
- Must contain letter: true
- Must contain digit: true
- First must be letter: true
- No adjacent equal: true
- Top-K: `10`

## Presentation-friendly repo naming

- **Repo name**: `passbound-lab`
- **GitHub description**: `Educational web app for constrained password cracking simulation using Backtracking, Branch and Bound, and heuristic search.`

## Suggested Git commands

```bash
git add .
git commit -m "Initial commit: PassBound Lab web app, C++ engine, docs, and tests"
git branch -M main
git remote add origin git@github.com:Niruuu2005/passbound-lab.git
git push -u origin main
```

## Important note

This project is framed as an **educational simulation**. It should be presented as a teaching tool for search strategies and algorithm analysis, not as a real password attack utility. The universe already contains enough bad ideas.
