# Architecture

## High-level design

```text
Browser UI -> Flask API -> C++ executable -> JSON response -> Browser UI
```

## Layers

### 1. Frontend
The frontend is built with plain HTML, CSS, and JavaScript. It provides:
- the simulation form
- result cards
- top-K table
- theory summary

This keeps the code simple and presentation-friendly.

### 2. Backend
The backend is a lightweight Flask app. It does three jobs:
- validates form input
- builds the C++ executable if needed
- runs the executable and returns JSON

### 3. C++ engine
The C++ engine contains the main algorithm. It handles:
- password rule checking
- backtracking search
- heuristic ordering
- branch and bound pruning
- ranking and reporting

## Why this architecture is a good fit
- keeps the algorithm in C++ as requested
- keeps the application easy to understand
- avoids unnecessary frontend complexity
- cleanly separates UI, API, and algorithm logic

## Data flow
1. user enters rules in the browser
2. frontend sends JSON to `/api/simulate`
3. backend converts that input into CLI arguments
4. backend runs the C++ executable
5. C++ returns JSON
6. backend forwards the result
7. frontend renders the result

## Design principle
The app should look like an **algorithm lab** or **cybersecurity learning tool**, not like a real attack console. The world has enough cringe already.
